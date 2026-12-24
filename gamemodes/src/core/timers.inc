#if defined _core_timers_included
	#endinput
#endif
#define _core_timers_included

// TimerStop kills a running timer and marks its variable as free (-1).
stock TimerStop(&timer)
{
	if(timer == -1)
		return;


	KillTimer(timer);
	timer = -1;
}
