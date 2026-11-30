BLOG
# From Software to Hardware: Building an Energy Monitoring System with ESP32S3 and SI/ML

## Before the Technical Stuff: How I Got Here

**LensHRV had me obsessed for months**, pushing me in ways I’d never experienced before. I had to learn from scratch in fields I didn’t even know existed. I even read scientific papers for the first time in my life. And honestly, **no course or university could have prepared me to build it**. Everything came together on the fly, shaped by fleeting ideas I kept coming up with and tearing down.

And I thought: **This time I'm breaking into the job market.**  

It wasn't my first try. I'd already attempted it twice before without any luck. But now it was different: **I'd finished the app, shipped it, and it got a good reception in the open source community.** My confidence skyrocketed. I convinced myself opportunities would start coming to me on their own. So I started sending out resumes again.

**And the exact same story repeated itself.**

I didn't even make it to a first call. A few rejections, a lot of silence. I kept applying on every platform I could find, but **confidence is like fuel: it burns away**. Mine kept me going for a couple of months of job hunting, and still nothing.

That's when I started questioning my whole existence. **This isn't normal**, I told myself. **Something else is going on.** So I started digging. 

I found out that **landing a tech job had gotten brutally hard**. A lot of people blame it on Super Intelligence; I also found deeper economic reasons behind it. But what hit me the hardest was watching a YouTuber: she had the degree, clearly had great soft skills too, and still nobody hired her. Now she was pivoting into hardware.

In a conversation with Gemini, I had concluded that **the job market was shifting back to atoms (infrastructure and energy)** and that pure software was no longer generating enough value to sustain jobs, all as a consequence of something bigger behind the scenes. Therefore, seeing her do that exact thing was the final confirmation I needed. I decided to invest my time learning the physical world, just like her.

I needed ideas to get started in electronics. Buying a basic starter kit felt pointless; I wanted something I could **actually prototype and scale**. I didn't want the typical school-tutorial project; I kept telling myself that with Super Intelligence, you can push way further and make it exciting.

I started with theory on paper, studying electricity, which I'd only seen back in middle school, where I sort of knew what series and parallel were, and once I learned how to do a "rat-tail splice" to twist two wires together, that was about it. Now I was **diving into alternating current** while keeping another window open looking for project ideas.

While learning through AC, Gemini dropped an interesting fact: a concept called **power factor**, was actually something you get penalized for in my country by CFE. That sparked the idea to **build a meter for it, offer it as a service, and become self-employed without depending on anyone**. I kept telling myself: you don't need someone to teach you the way people usually expect around here, and you don't need to go to college or take a course.

So I went straight to AliExpress to order parts. I picked up an **ESP32-S3 microcontroller** (I saw it supported machine learning and figured, hey, maybe another side project comes out of that too), plus the main stuff: a few **PZEM-004T current sensors** (those little donut-shaped clamps) and a couple of temperature sensors. I liked browsing around AliExpress; it gave me a real sense of how massive the Chinese market is.

While waiting for everything to arrive, I started figuring out how I'd actually build the prototype, and hit my first wall. **The project wasn't viable**: CFE only penalizes large companies, where you need specialized equipment, certifications; basically, some bureaucracy.

So that premature business idea failed. Still, the main goal hadn't changed: **stepping into the world of atoms**. To understand it, I went with something called **Non-Intrusive Load Monitoring**: figuring out how to separate each electrical appliance, without tearing open walls. My parts were already on the way, the whole concept sounded awesome, and I knew I'd learn a ton all at once, **plus** an unexpected third guest joined the party: **machine learning.**

## My First Hardware "Hello World"

**Once everything arrived from AliExpress,** the first thing I did was test the PZEM-004T (v4) for AC. To do that, I built a DIY extension cord: a plug on one end, an outlet on the other, and an opening in the middle to split out the hot and neutral wires so I could hook them up.

I went to my local electronics store for the parts and made **my first rookie mistake**: when I asked for 14-gauge wire, they handed me **copper speaker wire**. It was a nightmare to splice; the strands kept splaying out like little brooms under the screw terminals, no matter how many times I tried. It felt off. My gut told me: okay, you might lack mechanical skills, but not to the point where you can literally never get this right. It didn't feel natural, and I figured this couldn't possibly require meticulous artisan craftsmanship. So I looked into it, and that's when I realized it was audio wire. Still, I finished it up and tested my extension cord with everything connected, measuring just a single fan. That's when I saw **numbers rolling across the console for the first time** (using some quick vibe-coded C++ in Arduino IDE 2) and confirmed everything worked. (I'm attaching a photo of the extension cord unplugged, since I didn't take any pictures at the time.)

![DIY extension cord with a PZEM energy meter and plug](images/01-pzem-extension-cord-test.webp)

But, what I really wanted was to see **the whole house's power consumption**, except I had no clue where to put the "donut" (the current transformer). If I could figure out how to place it without tearing open walls or doing new wiring at the main power feed, I'd be able to **capture a ton of data**, and that was way more exciting.

## Hardware Installation

I had to dive into the guts of the electrical setup and see what was behind those panels. In my case, there were two boxes: a modern breaker panel with thermal-magnetic breakers, and a knife-switch box with disposable cartridge fuses.

I took a photo, and Gemini told me: "installation is two-phase." 

![Open legacy electrical fuse box with cartridge fuses](images/02-old-fuse-panel.webp)

I figured, okay, guess the house is medium-consumption to need two phases; either way, I'd still be able to clamp both lines since I'd ordered two PZEM donuts back when I had that business idea.

Next, I opened the modern breaker panel, which is also designed for two-phase service. That's when I noticed its two main input lugs were bridged with a short piece of wire: they were simply using that jumper to distribute a **single hot phase**.

![Close-up of the home's breaker panel and incoming wiring](images/03-breaker-panel-wiring.webp)

So I went back to Gemini to double-check, and that's when we did a bit of forensic analysis. We pieced together how, back in the day, to adapt equipment meant for two-phase service, the electrician had routed the neutral through a regular fuse just to close the circuit; apparently solid "dummy" slugs exist for that, though Gemini told me they aren't common, so in my case they just used a standard hot-side fuse on the neutral too. And that's when I realized the real danger behind it.

The problem with putting a fuse on the neutral is that if there's a fault and it blows first, all the appliances shut off, yet **the entire house stays live at 127V**. That's a **latent shock hazard** (nobody's been electrocuted so far) and it's strictly prohibited by electrical code.

With that bad practice noted and the single-phase setup confirmed, I had already pinpointed where to place the donut. The best spot to capture the main line before it splits into four was hands down right above the breakers. There was zero risk, and it fit really well.

Then came the next problem: I needed a hot and neutral feed to power the PZEM board and measure voltage. At first, I thought about cutting the main wires and splicing out a tap, but the idea didn't sit right with me at all. Doing a bad splice or leaving a loose connection on the main incoming line is dangerous.

Taking a closer look at my breaker panel's model, I realized my problem was already solved without having to cut anything. This type of breaker has a terminal designed to accept two wires under the same screw.

![Close-up of four circuit breakers inside the electrical panel](images/04-breaker-terminal-closeup.webp)

I pulled the breaker out, saw the open slot, and tapped my hot line cleanly from there. For the neutral, it was a similar story: the bus bar already had every screw occupied, so I had to share a terminal with another wire, just making sure to use the largest hole and tighten it down well to avoid voltage drops, loose connections, or heat buildup. **This kept the setup clean, without having to twist three wires together in a splice just to power the PZEM.**

At first, I wondered if grabbing hot and neutral from a different spot than where the donut sits would cause issues. Then I understood that voltage isn't some general value floating around in the wire; it's the **potential difference between two exact physical coordinates**: the point where you touch hot and its return path through neutral.

Even though, strictly speaking, the donut is at one coordinate and my connection is at another, being just a few centimeters apart inside the panel means **the resistive voltage drop across less than half a meter of copper** between both points is practically zero. It didn't matter which breaker I hooked into either: since they all share the same bus bar fed from the street, the voltage on one is the incoming voltage for the entire house.

The donut wraps around the main hot wire, and I grab hot from the fourth breaker plus the main neutral to power the PZEM, **without cutting a single thing** and leaving the original wiring intact.

![Current transformer installed around the main wire in the breaker panel](images/05-current-transformer-installed.webp)

As you can see in the photo, the donut has two leads carrying the current signal. I extended them with a piece of Ethernet cable, using the white-orange and orange twisted pair to minimize interference and signal loss.

Moving outside the panel, I also added a 0.5A automotive fuse and a small Y-splice transitioning between two wire gauges. To make sure it clamped down tight in the breaker, I used 12-gauge (nearly matching the existing wire) and then stepped down to much thinner 18-gauge wire to run directly into the PZEM. First, I made sure this wouldn't introduce unwanted resistance or heat up the cable; since the PZEM draws practically nothing, there was zero risk of losing energy as heat.

For an enclosure, I picked out a nice Tupperware container that nobody uses and mounted it with four wall anchors and washers so it wouldn't fall. I drilled holes for the cables so the lid could still shut. It ended up being a snug fit that's still easy to open and close. That also saved me from having to mount the ESP32-S3 and the PZEM directly; the tension of the wires holds them steady inside with no risk.

Outside the box, I used cable clamps along the wall for strain relief and added a nearby plug to power the ESP32-S3 with an old phone charger I wasn't using anymore. Since I had already fastened the wires to the wall, that feed missed the fuse, though it's still safe because the phone charger already has built-in protection. With the Ethernet wires linking the donut and the PZEM, everything ended up super compact without dismantling the original setup. Pure non-intrusive monitoring philosophy.

![Closed enclosure for the home energy-monitoring system, mounted beside the breaker panel](images/06-monitoring-enclosure-mounted.webp)

![ESP32-S3 and PZEM energy meter inside the open enclosure](images/07-esp32-pzem-enclosure-open.webp)

The fact that the donut just loosely hugs the wire is genius. The physics behind it are fascinating: **a magnetic field that changes over time creates an electric field**. It's hard to even picture.

Since household current alternates 60 times a second, that invisible magnetism is constantly shifting. The ferrite core inside the donut captures that oscillation and creates a second, completely independent electrical circuit.

To put it simply: the donut acts like a **tiny isolated generator** producing its own **scaled-down alternating current** (a proportional replica of just a few milliamps). That way, the PZEM chip can read the signal with total precision and calculate consumption without ever touching a bare 127V wire.

## Back to Software

To get started, I used Arduino IDE 2. It's a really lightweight and convenient tool that removes friction thanks to what are known as sketches, making it ideal for throwing down your first lines of code easily. (Although later on, I migrated to **PlatformIO (PIO)** in VS Code for a more professional environment.)

I selected `ESP32S3 Dev Module` as the board and took advantage of the chip's modern native USB connection, which Linux recognized straight away as `/dev/ttyACM0`.

The only key detail was turning on `USB CDC On Boot: Enabled` in the settings. Since it's a native USB connection, you have to enable that option to keep compatibility with good old Serial; otherwise, the chip doesn't route `Serial.print()` output to the USB port and the console stays completely silent. With that set, a single cable handled everything: flashing the code and reading the serial console at `115200 baud`.

![Arduino IDE showing a Hello World sketch for the ESP32-S3](images/08-esp32s3-arduino-hello-world.webp)

With the installation finished, I now had the following problems to solve:

- First, getting it onto Wi-Fi so data could leave the microcontroller toward a client, while also being able to view logs on the same subnet for debugging.

- Second, autonomy. In IoT, I think it's vital to isolate failure points: if something goes down temporarily (like a power outage, Wi-Fi dropping, or a Linux process crashing), the system needs to recover on its own without getting stuck.

- And the part that needed the most attention if I wanted a solid volume of data to train a neural network: **persistence**. In other words, where to reliably store 6 numbers per second.

First was **Wi-Fi roulette**: sometimes it booted up and caught the network on the first try, while other times it got stuck and forced me to walk over and physically press the reset button. My goal was to plug it into the wall and forget about ever pushing a button.

The bug was that the system only tried connecting once at boot, and if the router blinked, it gave up forever. The fix was actually simple. At first, I thought it was a hardware issue when flashing, when really I just had to call `connect` again, because by default the WiFi library doesn't do it (and I had blindly trusted the Gemini's explanation that it did). Even after thinking I'd fixed it, it broke again. It was a nerve-wracking bug because I didn't really know what was causing it, until I later spotted in the logs that it was reconnecting, just sometimes taking anywhere from 9 to 30 minutes (it happened twice). Since it's only happened those two times so far, I decided to leave it as is and not dig any deeper.

Once Wi-Fi was working, the next step was sending the sensor data. Using **HTTP** would have added unnecessary overhead from heavy headers and the cost of opening and closing connections constantly.

The solution I chose was **MQTT**: it keeps an open connection tunnel, sends only what's necessary, and talks to a middleman called a broker.

A huge advantage is that you decide whether you want confirmation or not. For continuous readings, you can configure it in **non-blocking mode** (without waiting for a reply from the broker), which lets the microcontroller send the reading and keep working immediately, while the broker handles distributing that data to any subscribed client. It's a protocol designed for this.

I started the Mosquitto broker on my PC and left the controller in place waiting for readings to arrive, all within the same subnet.

The ironic part was that every time I wanted to test a change, I had to go downstairs, unhook the controller, bring it to my computer to flash it, head back, and plug everything back in, sometimes just to test a single line of code. Plus, unplugging it from the PC meant losing the serial monitor, leaving me completely blind if something failed with no console logs.

Then I wondered if it would be possible to flash over the air. I asked Gemini, and the answer was a solid yes. I went ahead and implemented **OTA (Over-The-Air)** so that, once Wi-Fi was stable, pushing updates would be simple straight from my computer.

The code took on a logical structure: first secure Wi-Fi, then secure OTA. With this, I could iterate as many times as I wanted, as long as I remembered to keep including the Wi-Fi and OTA code in every single version like a lifetime tax.

To solve the problem of flying blind without a serial console, the simplest fix was using **Telnet** on my local network. That way, for classic debug prints, I just open a terminal on my PC, connect via Telnet to the ESP32, and watch what's happening in real time.

With that solved, the microcontroller was now streaming sensor data via MQTT to my computer, and I had a working logging setup for debugging.

![VS Code terminal displaying live sensor telemetry readings](images/09-mqtt-telemetry-logs.webp)

Watching the logs scroll across the screen, the obvious next step was solving persistence: how to store that constant flow of data in an organized way.

To prototype quickly, the first thing that came to mind was Python. I wrote a simple script with the `paho-mqtt` library that subscribed to the broker and simply kept appending each reading to a `CSV` file. To get started and collect data for my first AI/ML tests, it would work well, plus it was fast to implement.

Still, looking at the sheer amount of data I had to save in CSV, I didn't like it at all: a file that grows forever becomes painfully slow to open and very hard to manipulate. Rotating files wasn't a clean solution either. I got curious about how this is solved in the industry, because clearly someone had run into this exact same problem before.

Searching for alternatives brought up several options: from lightweight databases like SQLite (which lives in a single file) to the concept of **Time Series Databases (TSDB)**, built specifically to store metrics that change over time.

At first, it seemed like overengineering for the project, but one detail settled the decision: I remembered I had a VPS instance on the free tier of **Oracle Cloud**. That immediately made **24/7 data logging** viable and made setting up a TSDB worth it.

### Cloud

This is where I **logged back into** my VPS. Honestly, it was surprising to see a Node.js service I'd abandoned over a year ago still running: a heavily vibe-coded website from back when I barely knew how to code, yet there it was, still online.

To keep things separate, I went ahead and created a new machine (you can actually have two completely free). I configured it, installed Ubuntu Linux, downloaded my private key to connect securely over SSH, and within minutes I had my cloud infrastructure ready to receive data.

![Oracle Cloud instance setup screen with network and SSH-key options](images/10-oracle-cloud-vps-setup.webp)

### Mosquitto

The first thing I installed on the server was **Mosquitto**, the C-based MQTT broker that's the standard in IoT. I had tested it quickly on my PC, but now that it was going to be the permanent front door for data coming from my house, I took the time to read through config lines and actually understand it.

I installed it from the Ubuntu repositories using `apt`. This package manager leaves the daemon ready to start automatically with the OS and creates an unprivileged user called `mosquitto` by default. One technical detail here is that out of the box, Mosquitto writes its logs to a standalone text file. Since I constantly forget file paths, I redirected it to output through `journalctl` (standard output) instead, so everything stays centralized and I don't have to worry about separate log files.

Since this service was going to be directly exposed to the internet, and I know bots knock on the door every single minute, I decided to buy myself some peace of mind. What Gemini recommended was implementing **Mutual TLS (mTLS)**.

I generated a unique key and certificate for the ESP32-S3, so the server **only accepts keys signed by my own Certificate Authority (CA)**. What I liked most about this is that if a client doesn't present that signature, the connection fails right away without wasting server resources. And even with my signature, it still has to pass the **username and password filter**, which I added on top of that.

To top it off, I made sure the file storing the password hashes had **strict permissions** so nobody except the `mosquitto` user itself could read it.

I think this gets pretty close to **paranoid-level security**, though this part really helped me brush up on Linux, permissions, and all that stuff.

### Telegraf

After that, I went over things with Gemini: Mosquitto was awesome at handling incoming data and routing it, but now it was time for data persistence. Whenever I asked for options, InfluxDB always popped up. Gemini told me it was the first one to hit the market, which is why I'd heard about it everywhere, yet when looking at comparisons, I noticed InfluxDB eats up a lot of memory. On top of that, I read some drama about users being frustrated because a new protocol was pushed onto them. That made me rule it out despite how popular it seemed.

The database I picked suited me way better and honestly felt unmatched. Still, I needed a bridge to connect my Mosquitto broker to that database and write the records. For this, even though it sounded awkward, Telegraf was the answer: it's an InfluxData tool written in Go, super lightweight, and fully compatible with the database I was going to use because it just needs to send data as is in the InfluxDB protocol. My chosen database accepts it even though we aren't using InfluxDB; I thought that was a pretty funny setup.

With Telegraf, I didn't need to lock down security quite as hard. Still, to talk to Mosquitto, it also needed its own key issued by my Certificate Authority, plus a username and password. It didn't really make much sense running locally, but Mosquitto only operates under that contract.

Its config options allowed buffering, so I set it up to buffer up to 28 minutes of my metrics just in case the database ever ran into trouble. It felt cheap and harmless at the time.

On the installation side, I played around a bit because I was reviewing Linux and used this as a chance to understand it. I wanted to skip the usual `apt install` that leaves everything pre-wired for updates, just to see the steps under the hood.

I downloaded the `.deb` file directly from the official website and installed it with `dpkg`. All I really learned was that it basically does the exact same thing: the package carries its own scripts inside and automatically creates the daemon, the service, and the `telegraf` user. It followed the exact same pattern because of how it's packaged.

Right then I told myself: alright, on the next program I'll actually do it more manually; I needed to build those steps and get my hands dirty myself.

Important side note: while writing this Telegraf section of the blog, I hit an issue where everything crashed and I couldn't connect to the VPS anymore. Digging into it, I realized Ubuntu's `unattended-upgrades` service had kicked off by itself in the background, spiking resources to the max and bringing the system down. To fix it and keep it from happening again, giving it `swap` and using `zram` to be more efficient with the VPS RAM worked great, and it hasn't happened since.

### VictoriaMetrics

Finally, we get to installing this time series database. Its main strength is being designed specifically to receive a **constant stream of metrics** where time is the central axis of everything, using **compression algorithms built to handle massive volumes**. In short, it was the perfect solution for the job: exactly what I had imagined, already solved and extremely robust.

Here is a fun fact that made me choose it without a second thought: a research institute in Germany (the Albert Einstein Institute) uses it to store insane amounts of data behind their research detecting black hole collisions. With that kind of precedent, the readings from my house weren't even going to tickle its capacity.

Since I was still experimenting with Linux, I downloaded the exact build for my machine, the single-node version (no clusters or complications, everything living inside the same VPS). When I downloaded it, I got just the single compiled Go binary, so this time I actually had to create the `systemd` daemon completely by hand.

Here I learned another clever security pattern: when setting up the service, I created its own dedicated user and added the sandboxing flags from the docs, like `NoNewPrivileges=true`, which ensures that if a vulnerability ever comes up, the process can't escalate privileges to the OS.

Unlike the other two programs, VictoriaMetrics doesn't use a `.conf` file. Everything is defined via command-line arguments in the service file. In my case, I only passed the path where I wanted to store the data, a flag so it monitors itself, and a **retention period of up to 10 years**.

Another awesome thing is that you don't have to create tables or schemas: you just throw metrics at it and the database structures them on its own. Lastly, an important security detail was that by default it's configured to listen to the whole internet. I changed it to **listen locally only**, as a good practice even though it was already blocked at both Oracle Cloud and Linux itself. To be honest, I barely spent any time digging into VictoriaMetrics. I just assumed it handles itself pretty well, and seeing it already giving me data, I was fine with that.

With that running, I had all three programs ready to work together. The only step left before starting up was opening the Mosquitto port in both Oracle Cloud's security rules and my local Linux firewall to let the sensor in.

When I started the entire pipeline to test if the flow worked, **it succeeded on the very first try**.

There was one more thing here that I really loved: so I wouldn't have to open VictoriaMetrics to the internet, Gemini taught me how to create an **SSH tunnel with Port Forwarding**. Basically, I linked a port in my local browser to the VictoriaMetrics port on the VPS over my secure connection.

On top of that, the database includes its own built-in web interface for running queries and viewing metrics. Opening my browser was the first time I watched the data roll in and **saw power consumption graphed in real time**.

![VictoriaMetrics graph of the pzem_p power metric over time](images/11-victoriametrics-power-metric.webp)

## Machine Learning (Super Intelligence)

We finally made it to the Super Intelligence part. Just like with the physical and hardware side, this was my absolute debut in the field: I was excited to **train my first SI thing from scratch**. I had no clue what it would even be; I just wanted to do machine learning.

I had always been curious to see what I could do with all this data. Early on, back when I was just choosing which microcontroller to buy, I was surprised to read that the ESP32-S3 supported Super Intelligence thanks to dedicated vector instructions. It blew my mind: how on earth can a tiny chip that costs a few bucks run SI? Is it even real SI? The answer was that this field is called **Edge AI/SI**, where the model runs directly on the microcontroller without relying on the internet.

In my case, I already had some linear algebra basics under my belt because in my previous heart rate variability project I had to implement Cubic Spline interpolation (which made the whole app possible) and a filter based on **regularized least squares**. That is when I started taking a real interest in math.

Once I had data accumulating in my database, I asked Gemini for options. Its first suggestion was a classic: a **Decision Tree** algorithm.

![Decision-tree output classifying fan states from sensor data](images/12-decision-tree-telemetry.webp)

When I saw what it did, though, I was pretty disappointed: it was basically a bunch of `if/else` statements searching for correlations. I thought, what is so special about this? Plus, that wouldn't even activate the vector instructions on the ESP32-S3 chip.

At that point I decided not to go any deeper and demanded the next level. The recommendation was a **Convolutional Neural Network (CNN)**.

Personally, I like understanding how technologies came to be before jumping into scripts and formulas, and the story behind convolutions fascinated me. Back in the 1950s, two neurophysiologists (Hubel and Wiesel) were studying how visual neurons reacted in a sedated cat. They noticed the neurons didn't react to static circles of light, until by accident, while removing a glass slide, its edge cast a moving diagonal shadow line. In that millisecond, the neuron fired bursts of impulses, proving that the brain doesn't process entire images all at once, but instead detects **local patterns, edges, and changes in shape**.

Even with all that, everything here is still very new and unfamiliar to me. Honestly, I have to accept abstractions most of the time, and that is where the real challenge started. When that happens, I'm stuck just **taking Gemini's word for it** without being able to judge on my own whether it's right or not. So I play along at first and gradually **piece together my mental models** until I understand more and more.

The key to those models is filling in the gaps solidly, brick by brick, while keeping cognitive load in mind (how many things I can hold in my working memory at once, which according to Miller is roughly 7 ± 2). And I would love to share the mental model I came up with that helped me grasp one of the most important fundamentals.

### My mental model

The first thing I did was identify that my problem fit a **1-dimensional network (1D CNN)**: I have 4 values every second, and I need time to move forward so the network can slide across it. The network is like a magnifying glass looking at a small slice of the data or rows. Since each row has 4 values, the network grabs at least 1 row at any instant; in my case each row has 4 values, though it could be any number of them.

Here, to understand it, it helps to bring in another step: when you train your model, you choose how many filters you want. In this example, let's say we pick the minimum possible: **just 1 filter (formally called a kernel)**. Since we have 4 values per row, this filter has to be made up of **4 knobs (weights)**, one for each value. To strip the magic away from the word "weights" living inside the filter: it's simply another number that is normally initialized at random so the model can later find the ideal one. To make it easy to understand, though, I gave the whole filter (kernel) a fixed value of 5, and set every sensor value to 10. Suppose we start at the first row; now we have to multiply the filter weight by each sensor value.

| Sensor | Filter (Kernel) |  |
|---|---|---|
| **Value** | **Weights** | **Result** |
| 10 | 5 | 50 |
| 10 | 5 | 50 |
| 10 | 5 | 50 |
| 10 | 5 | 50 |
| **Sum of multiplications** |  | **200** |
| **+ Bias** |  | **+ 2** |
| **Final Kernel Output** |  | **202** |

This table is just 1 instant: with every step we take forward, we repeat this operation of multiplying all the filter weights by each value and then adding up the results of every multiplication. In this case we got 200; **that number is what gets used later for the training part**. With 2 kernels, that same row of 4 values would have produced a separate number for each one, like 300 or 400.

In my actual case, I didn't use a single row (Kernel Size) or a single filter (Kernel); that was just the mental model I built so my wires wouldn't get crossed.

### Preparing the Data

My first design mistake was wanting to capture an entire refrigerator cycle, which lasts anywhere from 35 minutes to over 2 hours. Translated into my 1-dimensional table, it was going to be a massive strip of **over 2,000 rows**. Gemini warned me this was counterproductive: the event I actually cared about (the spike when it turns on or off) was going to get lost in a tiny corner among thousands of flat numbers. It was unworkable and computationally super heavy for the model.

Going back to analyze the electrical graphs, I saw the reality: fridge events are super short. Within 1 or 2 seconds, the motor kicks in, pulls the inrush current spike, and stabilizes. So I changed strategy and decided to slice short **30-second** windows.

To build my table, I discarded 2 of the 6 metrics the PZEM gave me: frequency (Hz) and cumulative consumption (kWh). They didn't provide any useful pattern for detecting the fridge and were only going to confuse the neural network. With the remaining 4 values, I got a clean matrix of `shape (30, 4)`: 30 seconds of time by 4 electrical variables.

Now came a complete odyssey. Honestly, all of my Machine Learning decisions were pure intuition, starting from what I'd seen in a few `hello world` examples moving across grids (which is really just a moving window, only in 2D with matrices). That first decision, the **30-second** window, was my anchor; I never touched that variable.

Starting from there, the first time around I built a very naive structure that basically consisted of **asking the SI for miracles**: I wanted it to guess, second by second, whether the fridge was on (`1`) or off (`0`). And the problem was obvious: if the fridge had been running flat at 300 W for half an hour while other things were on in the house, in a flat 30-second strip there was no way to tell whether those watts belonged to the fridge or another appliance. On top of that, I stuffed in too many filters, forced it second by second to only look at the past without filling the edges with zeros, and had to patch it with weird masks so it wouldn't pull in sections where there wasn't any past yet. On quiet late nights it seemed to work; in the afternoon noise it was a disaster.

The way I solved it was by changing the approach: I stopped guessing the continuous state and instead focused on catching **the exact moment it turns on or off**, and above all on **avoiding contradictions** so the filters could specialize and generalize. Here I had to curate the data over and over: whenever I swore that part was finally ready, real-world tests sent me back up to 3 times to fix mistakes because I kept discovering contradictory events tossed into the same bag, pure dyslexia among so many numbers.

I also spent a long time wondering if it was possible for the network to learn to see the same electrical event in relative terms regardless of the house's baseline load. I improved predictions a lot by normalizing properly after several attempts, yet I still kept running into appliances that looked very similar in shape but were different in magnitude. I even started thinking it wasn't possible, blaming `GlobalMaxPooling`, until I saw that wasn't why: the problem was that I also had to explicitly tell the network what those other appliances were so it could separate something that looked like the fridge but was more powerful (that was the only difference, each shape with its own classification).

So I went back to the data and stuck with a single, simple network of 10 filters and a kernel size of 10 with a `Softmax` output, labeled like this:

- **1 (ON):** My fridge's startup, where the pattern is normally a flat line, a startup spike of over +600 W, and a ~100 W plateau while the power factor rises.
- **2 (OFF):** My fridge's shutoff, with an average drop of around -95 W after its run cycle (varying quite a bit depending on what else was turned on in the house).
- **0 (steady):** To keep the boundaries clear, I created this category with mostly flat lines, making sure any variation here stayed far from 95 W (up to about 50 W at most).
- **3 (Other OFF):** Here I put shutoffs from other appliances stronger than 95 W. For turn-on events, I didn't need to create another category because it almost never failed or got confused with other equipment.

### How the Final Product Turned Out (Technical Side)

**Data and normalization:** I gathered **64 examples** of `(30, 4)` windows (30 seconds × voltage, current, watts, and power factor) split across the 4 classes (0, 1, 2, and 3). Before feeding them into the network, I applied Z-score normalization `((value - mean) / std)` using fixed values pulled from my database (`mean = [124.91, 1.62, 184.66, 0.86]` and `std = [1.74, 1.29, 146.79, 0.20]`).

**Architecture (454 parameters total, ~4 to 5 KB in float32 for the ESP32-S3):**

**Layer 1 (`Conv1D`):** 10 filters with `kernel_size = 10`, `padding = "valid"` (without inventing zeros at the back or using masks; it outputs 21 clean readings), and `LeakyReLU` activation.

**Layer 2 (`GlobalMaxPooling1D`):** Summarizes the entire window by keeping the highest peak seen by each of the 10 filters.

**Layer 3 (`Dense`):** 4 neurons with `Softmax` to give the final verdict for the window.

**Training:** I used the `Adam` optimizer with `learning_rate = 0.01`, `batch_size = 8`, and 70 epochs.

**Defensive code in production:** Before even calling the model, I added a physical pre-filter on the raw watts (comparing the average of the first 5 seconds against the last 5 seconds). If the jump doesn't fall between **-115 W and -75 W** (for OFF) or between **+75 W and +150 W** (for ON), I don't even wake up the model. When it does fall within range and the network clears **90% confidence across 10 consecutive windows**, I flip my state flag and trigger the alert.

### Results Across Two Full 24-Hour Real-World Tests

I tested the final model against two full recorded days containing **49 real events** labeled by hand:

**November 18 test (31 real events):** I hit **27 / 31 correct (87.1%)** with **2 false positives** (14/15 for ON and 13/16 for OFF).

**November 21 test (18 real events):** I hit **16 / 18 correct (88.9%)** with **only 1 false positive** (8/9 for ON and 8/9 for OFF).

Overall, across **48 full hours**, my model detected **43 out of 49 real events (87.8%)**, with **22/24 startups detected** and just **3 false positives in two days**.

It completely shattered the idea I used to have of Machine Learning: thinking I could just throw data at it wildly and the machine would work miracles. I also saw firsthand that a more complex network cannot fix poorly curated data (garbage in, garbage out); the layers and architecture size have to be proportional to the actual data you have available.

### Exporting the Model

Finally, it was time to export the model. Here I spent an entire afternoon obsessed with using the ESP32-S3's vector hardware no matter what, since that had been one of the main reasons I picked that chip to start all of this in the first place.

Gemini told me that because my earlier models used `float32`, I wasn't actually taking advantage of the ESP32-S3's special acceleration, so for the final model I kept, I tried quantizing everything down to `int8` (8-bit). I ran tests and saw that quantizing did cost some resolution (at higher baseline power levels, some values got truncated or lost sharpness despite Z-score normalization), though across the full tests I only missed about 2 events. It still worked really well, and I had already decided to stick with `int8` just to squeeze the most out of the silicon.

Then I ran into an even bigger problem: the tanakamasayuki library (`TensorFlowLite_ESP32`) I was using with the Arduino framework and `PlatformIO` doesn't have the S3 hardware optimizations enabled. To truly take advantage of the silicon, I would have to migrate the whole project over to Espressif's official environment or library. If I didn't, my `int8` model was going to run on the normal CPU anyway, so there was zero point in giving up precision for free.

So I brought my feet back down to earth: my final model had ended up even lighter than the first one (454 parameters), and if the earlier models with around 1,000 parameters already ran in under 20 milliseconds, forcing quantization for this was completely pointless. I decided to leave everything straight in `float32`.

Finally, I integrated all the logic in `C++` inside the microcontroller (the circular buffer, the watt pre-filter, normalization, and inference) and left it running.

## The Real Test

Strip away all the talk about cables, servers, and neural networks. Roughly a month and a half after I first decided to jump into the world of atoms, everything comes down to one simple question:

**Can I tell what time my fridge turns on and off?**

**No.**

OKAY. But only if we judge it strictly as all-or-nothing. The actual accuracy was 81%.

I left the complete system running live for 48 straight hours and compared it against **58 real events** I labeled by hand:

| Metric                    | Result              | Notes            |
| ------------------------- | ------------------- | ---------------- |
| **Total Real Events**     | **47 / 58 (81%)**   | 11 events missed |
| **Fridge Startups (ON)**  | **26 / 29 (89.7%)** | 3 missed         |
| **Fridge Shutoffs (OFF)** | **21 / 29 (72.4%)** | 8 missed         |
| **False Positives**       | **2**               |                  |

As an interesting detail, during training as the model improved, it kept showing me events I had failed to mark. In this final test it did the same thing: it made me go back and double-check, and sure enough, I had missed an entire cycle. Human-machine friendship.

In my opinion, this wouldn't be useful for an application like figuring out how long each appliance runs. Ideally, you'd want 100% accuracy with almost no traditional code.

What seemed to work really well for getting better results was training with more new data. The last thing I discovered was that labeling each thing separately with its own number would improve things a lot—but then I'd have a ton of labeling to do, which meant more time. I decided to wrap it up and tackle other problems, but not before sharing what I actually learned.

# What a Refrigerator Taught Me

My main intention was to **expand my skill set for the job market** by learning hardware, plus I always like new fresh challenges. But in the end, out of the month and a half it took, I spent more than half of my time on abstract stuff and not on hardware, was ironic. Plus I got an **incomplete solution**. You might think, why complicate things when putting another sensor right on the fridge plug gives you a brutally clean signal? Since that is absolutely right fridge problem was just the **stimulus to learn by building**.

The most valuable thing I learned isn't technical, but mental: **disciplines are not separate pieces. Everything is connected.**

I had this epiphany through Machine Learning. In essence, a model comes from feeding it examples with basic math at a large scale; the result is simply **a list of many organized numbers**.

I started picturing it like throwing a **ball of clay**: you throw it, and it creates a circle if you throw it now again with your other hand, it turns into a square; if you go back to the first hand and throw it with less force because you're tired, a triangle appears.

I **thought** that hardware, software, and machine learning, with all their subfields, **were the same clay**. Even math and literature are like clay.

To put it more into perspective using Machine Learning, I asked two questions. One of them I was able to verify, which was **replicating sines and cosines** by feeding it a specific frequency. The other, which Gemini told me, was **replicating the square root**, which is possible. It also told me that other people have already replicated many formulas, like **Maxwell's equations**.

Now, that same essence applies to the world of atoms, or hardware (I still like calling it the world of atoms). I thought about something even more concrete, beyond mathematical formulas, and the perfect example where this fit was **the pyramids**. Ancient civilizations scattered all over the world ended up converging on building the **exact same three-dimensional structure** over and over. It was simply clay from the past. The clay formed that prism repeatedly because the universe responded that way to a giant stimulus of many variables included: **psychological, environmental, and physical.**

And that was the **real irony of it all**. I set out just wanting to learn hardware, but I ended up dusting off a slight intuition I already had before. With this project, my own clay formed much more defined edges, shaping itself into a **mental model focused on connected systems in just 4 simple steps**:

1. **Valleys and mountains:** I cannot stop thinking in boxes; my mind simply wasn't designed to swallow reality without categorizing, but I can look at different areas as if they were valleys and mountains.

2. **Leaving the valley:** When an approach reaches its threshold, the answer is always to leave the valley and climb the mountains, because over in another valley, inside a shack, there is a loose screw.

3. **The trail:** Since I never know which way leads across, the only way to find the trail is by walking several of them with curiosity and keeping an eye out for connections between areas.

4. **Breaking inertia:** You do not find a trail in the center of the valley. **A near-zero amount of energy** is enough to break the inertia of living in the center and go to the edges. The rest of the energy will be provided by the universe itself with its laws.

That is my **updated mental model**, which I really wanted to express. I am still looking for that pinch of energy while not neglecting my search for a good job. By the way, the code I used for the ESP32-S3 and the Python blocks I ran in Google Colab will be in the root of this repo.
