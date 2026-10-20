/*Description: This file is used to implement the Kalman Filter algorithm for estimating the State of Charge (SoC) of a battery based on measured voltage and current. 
               The Kalman Filter is a recursive algorithm that provides estimates of unknown variables by combining measurements over time, taking into account noise 
               and uncertainties in the measurements.

Algorithm Steps: 1] Initialize SoC and p (error covariance) 
                    SoC can be initialized using the OCV_to_SOC function based on the measured voltage, and p can be initialized to a reasonable value (e.g., 10).
                 
                 2] Predict the next state of charge (SoC) based on the previous estimate, measured current, and time step.
                    Here we are using Resistive model of the cell. Hence, the predicted SoC is calculated using the formula:
                    SoC_minus(k) = A*SoC_(k-1) - B*I(k-1) + w 
                 => SoC_minus(k) = A*SoC_(k-1) - delta(t)*I(k-1)/C + w 
                    where w = process noise, C = capacity of the cell, and delta(t) = time step, A = state transition matrix = 1.
                    P_minus(k) =  A*P(k-1)*A_transpose + Q
                 => P_minus(k) =  P(k-1) + Q
                    where Q = process noise covariance, and A = state transition matrix.
                 
                 3] Calculate the predicted output voltage based on the predicted SoC and measured current.
                    Vt_minus(k) = H*SOC(k) - R0*I(k) + vk
                    Vt_minus(k) = dOCV/dSOC * SOC(k) - R0*I(k) + vk
                    where vk = measurement noise, H = output matrix = dOCV/dSOC, and R0 = internal resistance of the cell.

                 4] Compute the Kalman Gain, which determines how much weight to give to the new measurement versus the prediction.
                    

                 5] Update the SoC estimate using the Kalman Gain and the difference between the measured voltage and predicted voltage.
                    

                 6] Update the error covariance for the next iteration.


*/

//#include <stdio.h>
#include <math.h>
#include <stdbool.h>

#include "DataProcessing.h"
#include "Is_Initialized_function.h"
#include "OCV_SOC_Slope_Table.h"

#define C       16200     //Capacity of the cell in Coulombs [4.5 Ah * 3600s]
#define R0      1.2       //Internal Resistance
#define A       1         //State Matrix 
#define D       R0        //Output Matrix
//#define Q                //Process Noise Covariance
//#define R                //Measurement Noise Covariance


float Kalman_Filter(float Vt_meas, float I_raw, float delta_t, volatile bool fault_flag){
   
   float I_Processed;
   I_Processed = DataProcessing(I_raw); //Convert the raw measured data to a usable form for the Kalman Filter algorithm.

   //Step 1: Delcaring & Initializating variables
   static float SOC_k;             //Use pointer and OCV_to_SOC function to initialize 
   static float SOC_minus_k;
   
   if(Is_Initialized(fault_flag) == false){
       SOC_k = get_SOC(Vt_meas);                   //Use pointer and OCV_to_SOC function to initialize 
   }

   float H; 

   static float Ik_minus1 = 0;
   static float Vt_minus_k;        //Yk_minus

   static float P_k = 10;          //Initialized P0 = 10(as of right now; can be changed) 
   static float P_minus_k;         //Pk_minus
   static float K;                 //kalman Gain
   float Q;
   float R;
    
   //Step 2: Prediction 
   //SoC_minus(k) = SoC_(k-1) - delta(t)*I(k-1)/C
   SOC_minus_k = A*SOC_k - (float) (((delta_t/C)*Ik_minus1)*100/C);      //Percentage Format
   //P_minus(k) =  A*P(k-1)*A_transpose + Q
   P_minus_k = P_k + (float) Q;

   //Step 3: Output Equation
   //Vt_pred = H*SoC_minus(k) - (R0)*I(k)
   H = get_slope(SOC_minus_k);
   Vt_minus_k = H*SOC_minus_k - (float)D*I_Processed;
   Ik_minus1 = I_Processed;

   //Step 4: Kalman Gain
   //k = P_minus(k)*H_transpose*(H*P_minus(k)*H_transpose + R)_inverse
   K = P_minus_k*H/(H*P_minus_k*H + R);
    
   //Step 5: SoC Estimation
   SOC_k =  SOC_minus_k + K*(Vt_meas - Vt_minus_k);

   //Step 6: Update error Covariance
   P_k = P_minus_k - K*H*P_minus_k;

   return SOC_k;
}
