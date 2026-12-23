#if defined _core_timers_included
	#endinput
#endif
#define _core_timers_included

// Timer_Stop kills a running timer and marks its variable as free (-1).
stock Timer_Stop(&timer)
{
	if(timer == -1) return;
	KillTimer(timer);
	timer = -1;
}
