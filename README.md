# Kalman-Filter-for-SoC-Estimation
As a part of academic curriculum, our project group is working on Active Battery Management System. Our goal with this project is to come up with our own circuit instead of using Monolithic ICs. The system is divided into three parts: SoC estimation, Cell-Balancing and Battery pack Protection. I am working on SoC estimation. Extended Kalman Filter (EKF) is used for SoC Estimation with Rint cell model. The detailed explanation of the Kalman Filter algorithm is in explained in [1]. 

The functions of the BMS we have implemented so far are: 
1. Voltage & Current Sensing
2. SoC Estimation
3. Cell-Balancing
4. Display the parameters on LCD screen

All of the above functions are handled using FreeRTOS. I have created 4 tasks and 1 mutex to handle read-write of shared variables. 

Basic Overview of each task:-

1. Voltage & Current Sensing: The incoming current analog signal is truncated from [-5V, 5V] to [0, 3.3V] to using non-inverting OP-AMP configuration to interface properly with the ADC.
Similarly, cell voltage signals are truncated from [0,5V] to [0,3.3V]. The task uses a function called Measurement() which uses ADC along with DMA to measure and store the signals into memory. The variables are converted by to human-readable format using DataProcessing() funuction. 

2. SoC Estimation: This task reads the values of Voltage and Pack Current and calculates the current & SoC of each cell and SoC of the entire pack and stores them. During 1st iteration of the task, the initial SoC value is initialized using Is_Initialized() function. 

3. Cell-Balancing: This task controls 2 switches for capacitor-based cell balancing. 

4. LCD Display: Display the Voltage, Current and SoC of the selected cell. An external button is used to change the selection of the cell. 

References used as the basis for Kalman Filter Algorithm:
1. https://ieeexplore.ieee.org/document/10223036


