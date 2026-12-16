
#ifndef VIDLESS_DEF_H
#define VIDLESS_DEF_H
#include "err.h"

#include <iostream>
#include <cstdlib>
#include <string>

#define RET_IF(cond, ...)									\
	if ((cond)) {											\
		return __VA_ARGS__;									\
	}

#define BREAK_IF(cond)										\
	if ((cond)) {											\
		break;												\
	}

#define NEXT_IF(cond)										\
	if ((cond)) {											\
		continue;											\
	}

#define LOG(txt)											\
	std::cout << "[VidLess] " << txt << "\n";				\

#define DIE(cond)											\
	if ((cond)) {											\
		LOG("Crash in file " << __FILE__ ":" << __LINE__);	\
		std::abort();										\
	}

#endif