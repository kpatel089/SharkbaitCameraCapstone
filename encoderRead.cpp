#include <iostream>		// Include all needed libraries here
#include "wiringPi.h"
extern "C" {
#include <iostream>		// Include all needed libraries here
#include "wiringPi.h"

	using namespace std;		// No need to keep using “std”

	// Function prototypes
	void highCycle(void);	
	void lowCycle(void);

	unsigned int firstHigh; // first high pulse of the cycle
	unsigned int secondHigh; // finishing high pulse of cycle
	unsigned int lowPulse; // falling edge of cycle

	bool firstPulse = true; // records if this is the first ever encoder rising edge
	unsigned int cycleTime; // total time for once cycle
	unsigned int highTime; // time encoder pin was high

	double dutyCycle; // duty cycle of encoder square wave
	double angle; // angle of encoder
	const double minCycle = 2.9; // percent
	const double maxCycle = 97.1; // percent

	int main()
	{
		wiringPiSetup();			// Setup the library
		pinMode(0, INPUT);		// Input for encoder input

		// Cause an interrupt when encoder goes high
		wiringPiISR(0, INT_EDGE_RISING, highCycle);

		// Cause an interrupt when encoder goes low
		wiringPiISR(0, INT_EDGE_FALLING, lowCycle);

		// Main program loop
		while (1)
		{
			if (!firstPulse)
			{
				dutyCycle = (highTime / cycleTime);
				angle = ((dutyCycle - minCycle) * 360) / (maxCycle - minCycle + 1);
			}
		}

		return 0;
	}
	// Our interrupt routines
	void highCycle(void)
	{	
		if (!firstPulse)
		{
			secondHigh = micros();
			cycleTime = secondHigh - firstHigh;
			highTime = lowPulse - firstHigh;
			firstHigh = secondHigh; 
		}
		else
		{
			firstHigh = micros();
			firstPulse = false;
		}
		
	}
	void lowCycle(void)
	{
		lowPulse = micros();
	}
}