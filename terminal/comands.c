#include "inc/comands.h"
#include <colors.h>
#include <dirent.h>
#include <stdio.h>

#define COMANDS_COUNT 7

const char comand_name[COMANDS_COUNT][16] = {"help", "view", "pwd", "clr",
                                             "wh", "cd", "revive"};
const char comand_disc[COMANDS_COUNT][256] = {
    "show this text\n", "show represent\n", "print work directory\n",
    "clear console\n", "what`s here - info about current directory\n", "change directory\n",
    "revive dumped process from 'dump/'"};

int view(void) {
	cli_clear();
	const char statue[24][24] = {
	    "    %%%", "   =====", "  &%&%%%&", "  %& < <% ",
	    "   &\\__/", "    \\ |____", "   .', ,  ()", "  / -.  _)| ",
	    " |_(_.    |", " '-'\\  )  |", " trs )    |", "    /  .  ).",
	    "   /    _. |", " /'---':.-'|", "(__.' /    /", " \\   ( /  /",
	    "  \\ /  _  | ", "   \\  |  '|", "   | . \\  |", "   |(     | ",
	    "   |  \\ \\ |", "    \\  )\\ |", "   __)/ / \\", "--\"--(_.Ooo'----"};
	for(int i = 0; i < 24; ++i) {
		set_crsr(55, 0);
		set_color(_GasPlasma, _TermBG);
		printf(statue[i]);
		printf("\n");
	}
	printf("====================================================================="
	       "=========================================================");
	set_color(0xFFBF00, 0x181513);
	return 0;
}

int wh(const char* current) {
	DIR dir;
	if(opendir(&dir, current) != 0) {
		printf("wh: cannot open directory\n");
		return -1;
	}

	DirInfo info;
	while(readdir(&dir, &info) == 0) {
		if(info.attr & ATTR_DIR)
			set_color(_Sky, _TermBG);
		else
			set_color(_Peach, _TermBG);

		printf("\n\t");
		printf(info.name);
	}

	set_color(_Amber, _TermBG);
	closedir(&dir);
	return 0;
}

int help(void) {
	printf("\n>> W3lc0m3 t0 t3rm h3lp "
	       "<<\n------------------------------------------------------\n");

	for(int i = 0; i < COMANDS_COUNT; ++i) {
		printf("- ");
		printf(comand_name[i]);
		printf("\t # ");
		printf(comand_disc[i]);
	}
	return 0;
}
