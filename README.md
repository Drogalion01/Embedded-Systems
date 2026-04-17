# Arduino Robotics Projects

Welcome to my Arduino robotics journey! This repository contains two robots I built during my engineering studies. Both projects taught me a lot about sensors, motors, and making things move and think on their own.

## Table of Contents

- [Fire-Fighting Robot (3rd Semester)](#fire-fighting-robot-3rd-semester)
- [Obstacle Avoidance Car (5th Semester)](#obstacle-avoidance-car-5th-semester)
- [Repository Structure](#repository-structure)
- [Getting Started](#getting-started)

---

## Fire-Fighting Robot (3rd Semester)

This was my first serious robotics project. The robot can detect fire using sensors, drive toward it, and spray water to put it out. I wanted to build something that could actually be useful in emergencies.

<img src="Photos/IMG_20241029_060355206_MP_AE.jpg" width="50%">

### What It Does

The robot has three flame sensors that watch for fire in different directions. When it spots a flame, it figures out where it's coming from and drives toward it. Once it's close enough, it stops and activates a water pump mounted on a servo motor to spray water and put out the fire.

### Parts I Used

- Arduino Board
- L293D Motor Driver
- 3 Flame Sensors
- Servo Motor
- Relay Module
- Water Pump
- 2 DC Motors and Wheels
- Robot Chassis
- Battery Pack

### Wiring

| Component           | Arduino Pin |
|---------------------|-----------|
| Motor IN1           | 9         |
| Motor IN2           | 8         |
| Motor IN3           | 7         |
| Motor IN4           | 6         |
| Right Flame Sensor  | A0        |
| Front Flame Sensor  | A1        |
| Left Flame Sensor   | A2        |
| Servo Motor         | A4        |
| Pump Relay          | A5        |

### How It Works

The robot constantly checks all three sensors looking for flames. When it finds one, it turns toward the strongest signal and drives forward. Once it gets close, it stops, turns on the pump, and sweeps the servo back and forth to cover the fire with water. After that, it goes back to watching for more fires.

### The Code

You can find the code in `Code/#include Servo.h.txt`. It reads the sensors continuously, controls the motors to move the robot around, and manages the pump and servo for spraying water.

---

---

## Obstacle Avoidance Car (5th Semester)

For my 5th semester, I built this car that drives around on its own without hitting things. It uses an ultrasonic sensor on a servo to look around and find the best path.

<img src="Photos/photo_6163679181510740821_w.jpg" width="50%">

### What It Does

The car measures how far away things are using an ultrasonic sensor. The sensor sits on a servo motor, so it can look left and right. When it sees an obstacle ahead, it stops, scans both directions, and turns toward whichever side has more space. Then it keeps going.

### Parts I Used

- Arduino UNO
- L293D Motor Shield
- 2 DC Motors
- Servo Motor
- HC-SR04 Ultrasonic Sensor
- Robot Chassis
- Battery Pack

### Wiring

| Component       | Connection |
|-----------------|------------|
| Left Motor      | M1         |
| Right Motor     | M4         |
| Sensor TRIG     | A0         |
| Sensor ECHO     | A1         |
| Servo           | Pin 10     |

### How It Works

The car drives forward while constantly checking the distance ahead. If something gets within 25cm, it stops and backs up a bit. Then the servo rotates the sensor to check left and right. It compares both sides and turns toward the one with more room. After turning, it continues driving forward.

### Libraries Needed

- AFMotor Library (install from Arduino Library Manager)
- Servo Library (already included with Arduino)

### The Code

The code is in `Code/obstacle_avoidance.ino`. It has functions to read the distance sensor, scan left and right, and control the motors in different directions.

---

---

## More Photos

Check the `Photos/` folder for more pictures and videos of both robots in action.

---

## Repository Structure

```
Arduino_Project/
|-- Code/
│   |-- #include Servo.h.txt
│   |-- obstacle_avoidance.ino
|-- Photos/
|-- Lab Report/
|-- README.md
```

---

## Getting Started

### Fire-Fighting Robot

1. Connect everything according to the wiring table
2. Open the code file in Arduino IDE
3. Upload it to your Arduino
4. Test it with a small flame (be careful!) and watch it work

### Obstacle Avoidance Car

1. Put the robot together and mount the sensor on the servo
2. Install the AFMotor library from the Library Manager
3. Upload the code to your Arduino
4. Put it on the floor with some boxes around and let it navigate

---

## Common Problems

### Fire-Fighting Robot
- Sensors not detecting: Check your wiring and sensor values in the code
- Pump not working: Make sure the relay is connected properly
- Weird movements: You might need to flip some motor directions in the code

### Obstacle Avoidance Car
- Bad distance readings: Check that the sensor has power and is wired correctly
- Motors not moving: Double-check all your motor shield connections
- Servo shaking: Check the servo power connection

---

---

## What I Learned

These projects taught me a lot about programming Arduino, working with sensors, controlling motors, and making robots that can make decisions on their own. I also learned how to design circuits and troubleshoot hardware problems.

## About Me

I'm Tanmoy Kumar Das, You can find more of my projects on [GitHub](https://github.com/tanmoykdas).

## License

Feel free to use this code for learning and your own projects. It's open-source and meant for educational purposes.

---

If you found this helpful, give it a star!
