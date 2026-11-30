# %% [markdown]
# # Refrigerator model: train, test and export
# This is the same code that ran in Colab, by blocks. It reads the 64 labeled windows,
# trains the network, replays a recorded day and finally exports the model for the ESP32-S3.

# %% Load the labeled windows
# Each file is 30 seconds of voltage, current, watts and power factor. Every file has one target.
import glob

import numpy as np
import pandas as pd

files = sorted(glob.glob("dataset/*.csv"))
len(files)
# should be 64

X = np.array(
    [
        pd.read_csv(f)[["pzem_v", "pzem_c", "pzem_p", "pzem_pf"]].values
        for f in files
    ]
)
y = np.array([pd.read_csv(f)["target"].values for f in files])
# Taken from the lifetime of my database, not from this training set
mean = np.array([124.9059, 1.6194, 184.6622, 0.8572])
std  = np.array([1.7388, 1.2894, 146.7853, 0.1968])

X = (X - mean) / (std + 1e-8)

print(X.shape, y.shape)
# (64, 30, 4) (64, 30)

# %% Train the network
# The same model as in the blog: 10 filters, the peak of each filter, and a softmax over the 4 classes.
import tensorflow as tf
from sklearn.metrics import confusion_matrix

tf.keras.utils.set_random_seed(42)

model = tf.keras.models.Sequential([
    tf.keras.layers.Input(shape=(30, 4)),
    tf.keras.layers.Conv1D(filters=10, kernel_size=10, padding="valid", activation="leaky_relu"),
    tf.keras.layers.GlobalMaxPooling1D(),
    tf.keras.layers.Dense(4, activation="softmax")
])

model.compile(
    optimizer=tf.keras.optimizers.Adam(learning_rate=0.01),
    loss='sparse_categorical_crossentropy',
    metrics=['accuracy'],
)

y_train = y[:, 0]

model.fit(X, y_train, epochs=70, batch_size=8, verbose=0)

predictions = np.argmax(model.predict(X, verbose=0), axis=1)
print(confusion_matrix(y_train, predictions))

# %% Replay one recorded day
# The model goes window by window, with the same watt pre-filter and the 90% confidence rule of the ESP32-S3.
test_file = "tests/18nov.csv"
# Also available: tests/21nov.csv and tests/48h.csv
columns = ["pzem_v", "pzem_c", "pzem_p", "pzem_pf"]
data = pd.read_csv(test_file)[columns].to_numpy(dtype=np.float32)

normalized = (data - mean.astype(np.float32)) / std.astype(np.float32)
windows = np.array([normalized[i:i+30] for i in range(len(normalized) - 29)])
probs = model.predict(windows, batch_size=512, verbose=0)

on_counter = 0
off_counter = 0
is_on = False
for i in range(len(probs)):
    second = i + 29
    start = np.mean(data[i:i+5, 2])
    end = np.mean(data[i+25:i+30, 2])
    delta = end - start
    if (-115 <= delta <= -75) or (75 <= delta <= 150):
        p_on = probs[i, 1]
        p_off = probs[i, 2]

        if delta >= 75 and p_on >= 0.90:
            on_counter += 1
            off_counter = 0
        elif delta <= -75 and p_off >= 0.90:
            off_counter += 1
            on_counter = 0
        else:
            on_counter = 0
            off_counter = 0
        if on_counter == 10:
            is_on = True
            print(f"Min {int(second // 60):3d} -> ON  at {p_on*100:5.1f}% | Delta: {delta:+6.1f} W | Flag: {is_on}")
        elif off_counter == 10:
            is_on = False
            print(f"Min {int(second // 60):3d} -> OFF at {p_off*100:5.1f}% | Delta: {delta:+6.1f} W | Flag: {is_on}")
    else:
        on_counter = 0
        off_counter = 0

# %% Export the model
# Here the trained network is saved as a .tflite file so the ESP32-S3 can run it.
converter = tf.lite.TFLiteConverter.from_keras_model(model)
modelo_tflite = converter.convert()
with open("mi_modelo.tflite", "wb") as f:
    f.write(modelo_tflite)

tf.lite.experimental.Analyzer.analyze(
    model_content=modelo_tflite
)
