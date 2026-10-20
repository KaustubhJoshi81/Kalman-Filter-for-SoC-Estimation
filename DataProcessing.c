//Convert the raw measured data (cell-voltage and cell-current) to a usable form for the Kalman Filter algorithm.

/*Cell current: 0-1.5V -> -ve currents      [-5 to 0A]
                1.5-3.0V -> +ve currents    [0 to 5A]
                1.5V = refernce (zero amps)
*/

float DataProcessing(float I_raw){

    float I_processed;
    I_processed = (I_raw - 1.5f) * (5.0f / 1.5f); //Convert the raw measured data to a usable form for the Kalman Filter algorithm.
    return I_processed;

}

