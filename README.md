# -emg-forearm-analysis
Surface EMG based muscle activity acquisition and analysis system for forearm muscles using Arduino and MATLAB.

**EMG-Based Forearm Muscle Control and Analysis**

This project is my independent implementation of a surface EMG-based forearm muscle sensing and signal-processing system. The system records electrical activity from multiple forearm muscles, processes the signals using an Arduino, and performs full digital signal processing and analysis in MATLAB to extract muscle activation patterns.

The purpose of this project is to create a biomedical signal acquisition and human–machine interface platform that can later be used for prosthetic control, robotic arms, wearable sensing, and rehabilitation research.

This is a complete pipeline, starting from muscle electrodes and ending at clean, interpretable muscle-activation signals.

This means the system does not only record EMG. It converts human muscle activity into usable control signals.

**System Overview**

The project is built around a full EMG → DSP → feature extraction → analysis workflow.

1. Data Acquisition (Arduino)

The Arduino reads raw electrical signals from EMG sensors placed on the forearm muscles.
It supports both single-sensor testing and full six-channel synchronized acquisition.

The system applies a real-time moving-average filter to reduce noise and streams the cleaned values over serial in CSV format. This allows easy logging of data for later analysis.

This stage turns muscle electrical activity into structured digital data.

2. Signal Processing and Analysis (MATLAB)

The recorded EMG data is processed in MATLAB using digital signal-processing techniques. The signals are band-pass filtered to isolate the EMG frequency range and notch filtered to remove power-line noise.

The signals are then rectified and smoothed to extract muscle activation envelopes. FFT-based frequency analysis is also performed to study the spectral content of the EMG.

This stage converts raw EMG into clear muscle-activation and effort signals.

**Muscle Channels**

The six-channel configuration records activity from three muscles on each arm.

**Left Arm**

Flexor Carpi Ulnaris (FCU) – wrist flexion and ulnar deviation
Pronator Teres (PT) – forearm rotation
Biceps Brachii (BB) – elbow flexion and force

**Right Arm**

Flexor Carpi Ulnaris (FCU)
Pronator Teres (PT)
Biceps Brachii (BB)

Each muscle is connected to a separate analog input on the Arduino.
Together, these channels form a three-degree-of-freedom biological control system per arm.

This means the system captures wrist, rotation, and force information from muscle activity.

**Repository Structure**

The project is organized as follows:

emg-forearm-analysis

arduino
  emg_single_channel.ino
  emg_six_channel.ino

matlab
  emg_single_channel_analysis.m
  emg_six_channel_analysis.m

data
  leftarm.csv
  rightarm.csv

README.md

**Arduino Implementation**
**Single-Channel Mode**

The file emg_single_channel.ino is used for testing and calibration of one EMG sensor.

It reads a single EMG input, applies a moving-average filter, and streams the filtered data over serial in CSV format.

This mode is useful for verifying electrode placement and signal quality.

**Six-Channel Mode**

The file emg_six_channel.ino reads six EMG sensors simultaneously.

Each channel is filtered using a moving average, and all six values are transmitted together as a synchronized CSV stream.

The output format is:

Time, Left_FCU, Left_PT, Left_BB, Right_FCU, Right_PT, Right_BB

This allows direct comparison between muscles and between arms.

**MATLAB Signal Processing**
**Single-Channel Analysis**

The file emg_single_channel_analysis.m loads a recorded CSV file, applies band-pass and notch filtering, rectifies the signal, extracts the activation envelope, and displays time-domain and frequency-domain plots.

This shows how raw EMG is converted into usable muscle activity.

**Six-Channel Analysis**

The file emg_six_channel_analysis.m processes all six channels independently.

It extracts muscle activation envelopes, performs FFT on each channel, and compares left and right arm activity.

This allows visualization of coordination, symmetry, and intensity of muscle use.

**How to Use**

First, upload the desired Arduino sketch to the board.
Open the Serial Monitor or a serial logging tool and record the EMG output to a CSV file.
Save the CSV file inside the data folder.

Next, open the corresponding MATLAB analysis script.
Set the file path to your CSV file and run the script to visualize muscle activation and frequency content.

**Results**

The processed signals clearly show:

Reduced noise and motion artifacts.
Distinct ON and OFF muscle activation periods.
Smooth activation envelopes.
Frequency content within the expected EMG band of about 20 to 150 Hz.
Clear differences and symmetry between left and right arms.

This confirms that the system measures real physiological muscle activity.

This means the platform is suitable for control and biomechanical analysis.

**Applications**

This system can be used for:

Myoelectric prosthetics
Robotic arm control
Gesture recognition
Rehabilitation devices
Wearable biomechanics
Human–machine interfaces

**Future Work**

Planned extensions include:

Real-time visualization
Gesture classification
Machine-learning-based activity recognition
Integration with robotic and assistive devices

**Author**

Sudais Ahmad Khan
Mechatronics 
