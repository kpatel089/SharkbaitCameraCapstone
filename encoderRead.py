import time
import pigpio

firstHigh = 0 # first high pulse of the cycle
secondHigh = 0 # finishing high pulse of cycle
lowPulse = 0 # falling edge of cycle

firstPulse = 0 # records if this is the first ever encoder rising edge
cycleTime = 0 # total time for once cycle
highTime = 0 # time encoder pin was high
dutyCycle = 0# duty cycle of encoder square wave
angle = 0 # angle of encoder
minCycle = 2.9 # percent
maxCycle = 97.1 # percent

rPi = pigpio.pi()

def highCycle():
	if not firstPulse:
		secondHigh = Time.time()
		cycleTime = secondHigh - firstHigh
		highTime = lowPulse - firstHigh
		firstHigh = secondHigh
	else:
		firstHigh = Time.time()
		firstPulse = false
def lowCycle():
	lowPulse = Time.time()

rPi.set_mode(17, pigpio.INPUT)

rPi.callback(17, pigpio.RISING_EDGE, highCycle)
rPi.callback(17, pigpio.FALLING_EDGE, lowCycle)

while 1:
	if not firstPulse:
		dutyCycle = (highTime / cycleTime);
		angle = ((dutyCycle - minCycle) * 360) / (maxCycle - minCycle + 1);
