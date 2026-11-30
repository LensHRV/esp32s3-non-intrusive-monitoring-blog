# Tests

This document belongs to the blog sections **Results Across Two Full 24-Hour Real-World Tests** and **The Real Test**.

## Time correction for November 18

A full day has 86,400 seconds, but that CSV only had 84,425 rows. It was missing 1,975 seconds (~33 minutes of gaps), split into 3 cuts:

| From           | Gap               | Accumulated drift |
| -------------- | ----------------- | ----------------- |
| 00:00 to 09:36 | 0 s (exact 1:1)   | 0 s               |
| 09:36          | 95 s (~1.6 min)   | 95 s              |
| 21:20          | 308 s             | 403 s (~6.7 min)  |
| 22:09 to 22:35 | 1,574 s (~26 min) | 1,977 s (~33 min) |

Real clock times are recovered by adding the accumulated drift; that is why the detection printed at Min 1325 of the run actually happened at 22:37:40.

## November 18 test

### My labels

| # | Time | Event |
|---|---|---|
| 1 | 01:45 | Fridge OFF |
| 2 | 02:35 | Fridge ON |
| 3 | 03:18 | Fridge OFF |
| 4 | 04:08 | Fridge ON |
| 5 | 04:42 | Fridge OFF |
| 6 | 05:33 | Fridge ON |
| 7 | 06:04 | Fridge OFF |
| 8 | 06:54 | Fridge ON |
| 9 | 07:22 | Fridge OFF |
| 10 | 08:13 | Fridge ON |
| 11 | 08:41 | Fridge OFF |
| 12 | 09:30 | Fridge ON |
| 13 | 10:03 | Fridge OFF |
| 14 | 10:53 | Fridge ON |
| 15 | 11:20 | Fridge OFF |
| 16 | 12:10 | Fridge ON |
| 17 | 12:51 | Fridge OFF |
| 18 | 13:22 | Fridge ON |
| 19 | 13:51 | Fridge OFF |
| 20 | 14:41 | Fridge ON |
| 21 | 15:17 | Fridge OFF |
| 22 | 16:02 | Fridge ON |
| 23 | 16:57 | Fridge OFF |
| 24 | 17:47 | Fridge ON |
| 25 | 18:25 | Fridge OFF |
| 26 | 19:15 | Fridge ON |
| 27 | 19:59 | Fridge OFF |
| 28 | 20:27 | Fridge ON |
| 29 | 21:48 | Fridge OFF |
| 30 | 22:38 | Fridge ON |
| 31 | 23:27 | Fridge OFF |

### What the model detected

| #   | Label     | Detected | Match |
| --- | --------- | -------- | ----- |
| 1   | 01:45 OFF | 01:44:38 | ✅     |
| 2   | 02:35 ON  | 02:34:54 | ✅     |
| 3   | 03:18 OFF | 03:17:19 | ✅     |
| 4   | 04:08 ON  | 04:07:35 | ✅     |
| 5   | 04:42 OFF | 04:42:04 | ✅     |
| 6   | 05:33 ON  | 05:32:21 | ✅     |
| 7   | 06:04 OFF | 06:03:24 | ✅     |
| 8   | 06:54 ON  | 06:53:40 | ✅     |
| 9   | 07:22 OFF | 07:23:05 | ✅     |
| 10  | 08:13 ON  | 08:13:20 | ✅     |
| 11  | 08:41 OFF | 08:41:33 | ✅     |
| 12  | 09:30 ON  | 09:31:49 | ✅     |
| 13  | 10:03 OFF | 10:03:18 | ✅     |
| 14  | 10:53 ON  | 10:53:35 | ✅     |
| 15  | 11:20 OFF | missed   | ❌     |
| 16  | 12:10 ON  | 12:10:40 | ✅     |
| 17  | 12:51 OFF | 12:52:07 | ✅     |
| 18  | 13:22 ON  | 13:22:04 | ✅     |
| 19  | 13:51 OFF | 13:51:51 | ✅     |
| 20  | 14:41 ON  | 14:42:08 | ✅     |
| 21  | 15:17 OFF | 15:17:49 | ✅     |
| 22  | 16:02 ON  | 16:02:32 | ✅     |
| 23  | 16:57 OFF | 16:57:18 | ✅     |
| 24  | 17:47 ON  | 17:47:34 | ✅     |
| 25  | 18:25 OFF | 18:25:38 | ✅     |
| 26  | 19:15 ON  | 19:15:54 | ✅     |
| 27  | 19:59 OFF | 19:59:31 | ✅     |
| 28  | 20:27 ON  | 20:27:25 | ✅     |
| 29  | 21:48 OFF | missed   | ❌     |
| 30  | 22:38 ON  | missed   | ❌     |
| 31  | 23:27 OFF | missed   | ❌     |

Extra detections that match no label: **22:13:27** and **21:50:37** (false positives).

### Result

| | ON | OFF | Total |
|---|---|---|---|
| Correct | 14 / 15 | 13 / 16 | **27 / 31 (87.1%)** |
| False positives | 1 | 1 | **2** |

## November 21 test

### My labels

| # | Time | Event |
|---|---|---|
| 1 | 00:36 | Fridge OFF |
| 2 | 01:26 | Fridge ON |
| 3 | 05:22 | Fridge OFF |
| 4 | 06:11 | Fridge ON |
| 5 | 07:07 | Fridge OFF |
| 6 | 07:57 | Fridge ON |
| 7 | 08:41 | Fridge OFF |
| 8 | 09:27 | Fridge ON |
| 9 | 10:53 | Fridge OFF |
| 10 | 10:40 | Fridge ON |
| 11 | 11:23 | Fridge OFF |
| 12 | 12:06 | Fridge ON |
| 13 | 13:26 | Fridge OFF |
| 14 | 14:06 | Fridge ON |
| 15 | 18:31 | Fridge OFF |
| 16 | 18:40 | Fridge ON |
| 17 | 18:59 | Fridge OFF |
| 18 | 23:56 | Fridge ON |

### What the model detected

| # | Label | Detected | Match |
|---|---|---|---|
| 1 | 00:36 OFF | 00:36:07 | ✅ |
| 2 | 01:26 ON | 01:26:24 | ✅ |
| 3 | 05:22 OFF | 05:22:47 | ✅ |
| 4 | 06:11 ON | 06:11:09 | ✅ |
| 5 | 07:07 OFF | 07:07:27 | ✅ |
| 6 | 07:57 ON | 07:57:44 | ✅ |
| 7 | 08:41 OFF | 08:41:54 | ✅ |
| 8 | 09:27 ON | 09:27:23 | ✅ |
| 9 | 10:53 OFF | 10:54:09 | ✅ |
| 10 | 10:40 ON | missed | ❌ |
| 11 | 11:23 OFF | 11:23:21 | ✅ |
| 12 | 12:06 ON | 12:07:03 | ✅ |
| 13 | 13:26 OFF | 13:27:21 | ✅ |
| 14 | 14:06 ON | 14:07:13 | ✅ |
| 15 | 18:31 OFF | 18:31:46 | ✅ |
| 16 | 18:40 ON | 18:40:54 | ✅ |
| 17 | 18:59 OFF | missed | ❌ |
| 18 | 23:56 ON | 23:56:29 | ✅ |

Extra detection that matches no label: **23:18:38** (false positive).

### Result

| | ON | OFF | Total |
|---|---|---|---|
| Correct | 8 / 9 | 8 / 9 | **16 / 18 (88.9%)** |
| False positives | 0 | 1 | **1** |

## Two-day live test: November 24 to 26

This was the live test. None of these events were used for training, unlike the manual 24-hour tests above.

### Day 24

| # | Time | Event |
|---|---|---|
| 1 | 13:13 | Fridge ON |
| 2 | 14:00 | Fridge OFF |
| 3 | 14:44 | Fridge ON |
| 4 | 16:19 | Fridge OFF |
| 5 | 16:48 | Fridge ON |
| 6 | 17:31 | Fridge OFF |
| 7 | 18:11 | Fridge ON |
| 8 | 19:50 | Fridge OFF |
| 9 | 20:41 | Fridge ON |
| 10 | 21:27 | Fridge OFF |
| 11 | 21:44 | Fridge ON |
| 12 | 22:43 | Fridge OFF |
| 13 | 22:51 | Fridge ON |

### Day 25

| # | Time | Event |
|---|---|---|
| 1 | 00:20 | Fridge OFF |
| 2 | 01:08 | Fridge ON |
| 3 | 01:54 | Fridge OFF |
| 4 | 02:45 | Fridge ON |
| 5 | 03:28 | Fridge OFF |
| 6 | 04:18 | Fridge ON |
| 7 | 04:57 | Fridge OFF |
| 8 | 05:48 | Fridge ON |
| 9 | 06:25 | Fridge OFF |
| 10 | 07:15 | Fridge ON |
| 11 | 07:50 | Fridge OFF |
| 12 | 08:41 | Fridge ON |
| 13 | 09:15 | Fridge OFF |
| 14 | 09:43 | Fridge ON |
| 15 | 10:15 | Fridge OFF |
| 16 | 10:54 | Fridge ON |
| 17 | 12:35 | Fridge OFF |
| 18 | 13:25 | Fridge ON |
| 19 | 14:11 | Fridge OFF |
| 20 | 14:55 | Fridge ON |
| 21 | 16:54 | Fridge OFF |
| 22 | 17:35 | Fridge ON |
| 23 | 18:30 | Fridge OFF |
| 24 | 19:17 | Fridge ON |
| 25 | 20:37 | Fridge OFF |
| 26 | 21:24 | Fridge ON |
| 27 | 22:17 | Fridge OFF |
| 28 | 22:53 | Fridge ON |

### Day 26

| # | Time | Event |
|---|---|---|
| 1 | 00:01 | Fridge OFF |
| 2 | 00:39 | Fridge ON |
| 3 | 02:17 | Fridge OFF |
| 4 | 03:07 | Fridge ON |
| 5 | 03:50 | Fridge OFF |
| 6 | 04:40 | Fridge ON |
| 7 | 05:17 | Fridge OFF |
| 8 | 06:08 | Fridge ON |
| 9 | 06:41 | Fridge OFF |
| 10 | 07:32 | Fridge ON |
| 11 | 08:05 | Fridge OFF |
| 12 | 08:55 | Fridge ON |
| 13 | 09:39 | Fridge OFF |
| 14 | 10:15 | Fridge ON |
| 15 | 10:49 | Fridge OFF |
| 16 | 11:39 | Fridge ON |
| 17 | 12:15 | Fridge OFF |

### Time correction for the live run

The live data came back from VictoriaMetrics with **2,161 missing seconds (~36 minutes) in 13 gaps** inside the window (24 Nov 13:00 to 26 Nov 12:20). Nothing was interpolated: every row keeps its real second, so the detections below are already in real clock time.

| Second range | Local time | Length |
|---|---|---|
| 5786-5787 | 24 Nov 14:36:26 | 2 s |
| 80671-80847 | 25 Nov 11:24:31 | 177 s |
| 83153-84553 | 25 Nov 12:05:53 | 1,401 s |
| 92766-92774 | 25 Nov 14:46:06 | 9 s |
| 93202-93257 | 25 Nov 14:53:22 | 56 s |
| 95350-95353 | 25 Nov 15:29:10 | 4 s |
| 104132-104463 | 25 Nov 17:55:32 | 332 s |
| 106404-106407 | 25 Nov 18:33:24 | 4 s |
| 112921 | 25 Nov 20:22:01 | 1 s |
| 119132-119269 | 25 Nov 22:05:32 | 138 s |
| 158675-158689 | 26 Nov 09:04:35 | 15 s |
| 161506-161516 | 26 Nov 09:51:46 | 11 s |
| 168711-168721 | 26 Nov 11:51:51 | 11 s |

### What the model detected

| # | Label | Detected | Match |
|---|---|---|---|
| 1 | 24 13:13 ON | 13:13:47 | ✅ |
| 2 | 24 14:00 OFF | 14:00:28 | ✅ |
| 3 | 24 14:44 ON | 14:45:03 | ✅ |
| 4 | 24 16:19 OFF | 16:19:17 | ✅ |
| 5 | 24 16:48 ON | 16:48:12 | ✅ |
| 6 | 24 17:31 OFF | 17:32:04 | ✅ |
| 7 | 24 18:11 ON | missed | ❌ |
| 8 | 24 19:50 OFF | missed | ❌ |
| 9 | 24 20:41 ON | 20:41:18 | ✅ |
| 10 | 24 21:27 OFF | 21:27:42 | ✅ |
| 11 | 24 21:44 ON | 21:44:40 | ✅ |
| 12 | 24 22:43 OFF | missed | ❌ |
| 13 | 24 22:51 ON | 22:51:48 | ✅ |
| 14 | 25 00:20 OFF | missed | ❌ |
| 15 | 25 01:08 ON | 01:08:09 | ✅ |
| 16 | 25 01:54 OFF | 01:55:02 | ✅ |
| 17 | 25 02:45 ON | 02:45:19 | ✅ |
| 18 | 25 03:28 OFF | 03:28:06 | ✅ |
| 19 | 25 04:18 ON | 04:18:22 | ✅ |
| 20 | 25 04:57 OFF | 04:57:57 | ✅ |
| 21 | 25 05:48 ON | 05:48:13 | ✅ |
| 22 | 25 06:25 OFF | 06:25:24 | ✅ |
| 23 | 25 07:15 ON | 07:15:40 | ✅ |
| 24 | 25 07:50 OFF | 07:51:13 | ✅ |
| 25 | 25 08:41 ON | 08:41:29 | ✅ |
| 26 | 25 09:15 OFF | missed | ❌ |
| 27 | 25 09:43 ON | 09:43:23 | ✅ |
| 28 | 25 10:15 OFF | missed | ❌ |
| 29 | 25 10:54 ON | missed | ❌ |
| 30 | 25 12:35 OFF | missed | ❌ |
| 31 | 25 13:25 ON | 13:25:58 | ✅ |
| 32 | 25 14:11 OFF | 14:11:23 | ✅ |
| 33 | 25 14:55 ON | 14:55:51 | ✅ |
| 34 | 25 16:54 OFF | 16:53:59 | ✅ |
| 35 | 25 17:35 ON | 17:35:50 | ✅ |
| 36 | 25 18:30 OFF | 18:30:36 | ✅ |
| 37 | 25 19:17 ON | 19:17:45 | ✅ |
| 38 | 25 20:37 OFF | 20:37:20 | ✅ |
| 39 | 25 21:24 ON | 21:24:42 | ✅ |
| 40 | 25 22:17 OFF | 22:17:26 | ✅ |
| 41 | 25 22:53 ON | 22:54:01 | ✅ |
| 42 | 26 00:01 OFF | missed | ❌ |
| 43 | 26 00:39 ON | 00:39:55 | ✅ |
| 44 | 26 02:17 OFF | 02:17:24 | ✅ |
| 45 | 26 03:07 ON | 03:07:40 | ✅ |
| 46 | 26 03:50 OFF | 03:50:12 | ✅ |
| 47 | 26 04:40 ON | 04:40:28 | ✅ |
| 48 | 26 05:17 OFF | 05:17:25 | ✅ |
| 49 | 26 06:08 ON | 06:07:41 | ✅ |
| 50 | 26 06:41 OFF | 06:42:11 | ✅ |
| 51 | 26 07:32 ON | 07:32:27 | ✅ |
| 52 | 26 08:05 OFF | missed | ❌ |
| 53 | 26 08:55 ON | 08:55:35 | ✅ |
| 54 | 26 09:39 OFF | 09:39:46 | ✅ |
| 55 | 26 10:15 ON | missed | ❌ |
| 56 | 26 10:49 OFF | 10:49:32 | ✅ |
| 57 | 26 11:39 ON | 11:39:50 | ✅ |
| 58 | 26 12:15 OFF | 12:15:26 | ✅ |

Extra detections that match no label: **24 13:31:18** and **24 21:40:57** (false positives).

### Result

| | ON | OFF | Total |
|---|---|---|---|
| Correct | 26 / 29 | 21 / 29 | **47 / 58 (81.0%)** |
| False positives | 0 | 2 | **2** |

