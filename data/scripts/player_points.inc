@ Gains of the player's own stats: max AP (action points), max IP (item points), TP (trainer
@ points) and KP (knowledge points), announced with the level-up fanfare. (The TP for beating
@ trainers are gained silently: CountBeatenTrainersForTP.) How much of them there is to gain
@ and their caps are the settings of include/constants/player_stats.h.

@ Raises the player's max IP by VAR_0x8000 and tells them how much they gained (nothing, if max
@ IP is as high as it gets).
Common_EventScript_GainIP::
	callnative IncreasePlayerIP
	goto_if_eq VAR_0x8000, 0, Common_EventScript_NopReturn
	buffernumberstring STR_VAR_1, VAR_0x8000
	playfanfare MUS_LEVEL_UP
	message Common_Text_GainedIP
	waitmessage
	waitfanfare
	waitbuttonpress
	return

@ Every GYM leader is worth max AP, max IP, TP and KP the first time the player beats them.
@ Call this once, right after setting the leader's FLAG_DEFEATED_ flag (of sGymLeaderFlags):
@ max AP is counted from those flags. It tells the player what they gained (nothing, if all
@ four are as high as they get). Changes VAR_RESULT.
Common_EventScript_GymLeaderPoints::
	callnative GiveGymLeaderPoints
	goto_if_eq VAR_RESULT, 0, Common_EventScript_NopReturn
	playfanfare MUS_LEVEL_UP
	message gStringVar4
	waitmessage
	waitfanfare
	waitbuttonpress
	return

Common_Text_GainedIP:
	.string "You gained {STR_VAR_1} IP!$"
