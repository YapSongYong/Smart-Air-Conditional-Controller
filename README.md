\# Smart Air Conditioning System (SmartAC)



\## 📌 Project Overview



SmartAC is an Arduino-based smart air conditioning simulation system designed to monitor room temperature and provide users with control over temperature settings and fan operation.



The system uses a temperature sensor to measure the surrounding temperature. Users can select their desired temperature using physical buttons, while the system compares the selected temperature against the actual room temperature.



Based on the temperature difference, the system provides visual and audio feedback through LEDs, a buzzer and a 4-digit TM1637 display. Users can also configure a countdown timer for the fan operation.



\## ✨ Features



\- \*\*Temperature Monitoring\*\* – Measures the surrounding temperature using an NTC temperature sensor.

\- \*\*Temperature Selection\*\* – Allows users to select their desired temperature between 20°C and 30°C.

\- \*\*Temperature Comparison\*\* – Compares the measured room temperature with the user's selected temperature.

\- \*\*Fan Timer Selection\*\* – Allows users to select a timer of 10, 20, 30 or 40 seconds.

\- \*\*LED Indicators\*\* – Uses red, green and blue LEDs to indicate different system states.

\- \*\*Buzzer Notifications\*\* – Provides audio feedback for user interactions and system events.

\- \*\*Digital Display\*\* – Displays the selected temperature, measured temperature, timer countdown and system status.

\- \*\*System ON/OFF Control\*\* – Uses a physical button to toggle the system between ON and OFF states.



\## 🛠️ Hardware Components



| Component | Purpose |

|---|---|

| Arduino board | Main microcontroller |

| NTC Temperature Sensor | Measures room temperature |

| TM1637 4-Digit Display | Displays temperature and timer |

| Passive Buzzer | Provides audio notifications |

| Red LED | Indicates system OFF state |

| Green LED | Indicates temperature/fan-related status |

| Blue LED | Indicates system operating status |

| Button K1 | Turns system ON/OFF and confirms selections |

| Button K2 | Scrolls through temperature and timer options |



\## ⚙️ How It Works



\### 1. System Activation

The user presses Button K1 to turn on the system. The display and LEDs update to indicate that the system is active.



\### 2. Temperature Selection

The user can press Button K2 to scroll through the available temperature settings, ranging from 20°C to 30°C.



Button K1 confirms the selected temperature.



\### 3. Temperature Comparison

The system measures the surrounding temperature and compares it with the user's selected temperature.



There are three possible outcomes:



\- \*\*Actual temperature equals selected temperature:\*\* The selected temperature is displayed, followed by a buzzer notification.

\- \*\*Actual temperature is higher than selected temperature:\*\* The system activates its temperature-related LED indicators and prompts the user to select a fan timer.

\- \*\*Actual temperature is lower than selected temperature:\*\* The system updates the LED indicators and provides a buzzer notification.



\### 4. Fan Timer Configuration

When the measured temperature is higher than the selected temperature, the user can configure a timer.



Available timer options:

\- 10 seconds

\- 20 seconds

\- 30 seconds

\- 40 seconds



Button K2 scrolls through the timer options, while Button K1 confirms the selection.



\### 5. Timer Countdown

After the timer is selected, the TM1637 display shows the countdown.



Once the countdown reaches zero, the buzzer produces an audio notification.



\### 6. System Deactivation

The user can press Button K1 to toggle the system OFF after the routine has completed. The LEDs and display update to indicate that the system is inactive.



\## 🔌 Pin Configuration



| Component | Arduino Pin |

|---|---|

| NTC Temperature Sensor | A1 |

| Passive Buzzer | D3 |

| Red LED | D4 |

| Green LED | D5 |

| Blue LED | D6 |

| Button K1 | D8 |

| Button K2 | D9 |

| TM1637 CLK | D10 |

| TM1637 DIO | D11 |



\## 📚 Libraries Used



The project uses the following Arduino libraries:



\- `Wire.h`

\- `RichShieldNTC.h`

\- `RichShieldPassiveBuzzer.h`

\- `RichShieldTM1637.h`



Make sure the required libraries are installed before uploading the program to your Arduino board.



\## 🚀 Getting Started



1\. Connect the hardware components according to the pin configuration.

2\. Install the required Arduino libraries.

3\. Open `SmartAC.ino` using the Arduino IDE.

4\. Connect your Arduino board to your computer.

5\. Select the correct board and COM port.

6\. Upload the program.

7\. Start the system using Button K1.



\## 💡 Project Objective



The objective of this project is to demonstrate how a microcontroller can interact with sensors, buttons and output components to create a basic automated temperature-control system.



It combines temperature sensing, conditional logic, user input, digital displays and countdown timers into one integrated Arduino project.



\---



\*\*Note:\*\* This project currently demonstrates the control logic and user interface of a smart air conditioning system. It does not directly control a physical air conditioner or fan motor.

