//MADE BY CLAUDE (visual)
#ifndef DISPLAY_H_
#define DISPLAY_H_


#include <iostream>
#include <string>
#include <thread>
#include <chrono>


namespace Color {
	const std::string RED     = "\033[31m";
	const std::string GREEN   = "\033[32m";
	const std::string YELLOW  = "\033[33m";
	const std::string MAGENTA = "\033[35m";
	const std::string CYAN    = "\033[36m";
	const std::string BOLD    = "\033[1m";
	const std::string RESET   = "\033[0m";
}


inline int& textDelayMs() {
	static int delay = 25;     
	return delay;
}


inline void sleepMs(int ms) {
	if (textDelayMs() == 0) return;
	std::this_thread::sleep_for(std::chrono::milliseconds(ms));
}


inline void typewriter(const std::string& text) {
	for (char c : text) {
		std::cout << c << std::flush;
		if (textDelayMs() > 0 && c != ' ' && c != '\n')
			std::this_thread::sleep_for(std::chrono::milliseconds(textDelayMs()));
	}
}


inline std::string healthBar(int hp, int maxHp, int width = 10) {
	if (maxHp <= 0) maxHp = 1;
	if (hp < 0) hp = 0;
	int filled = hp * width / maxHp;
	if (hp > 0 && filled == 0) filled = 1;    
	int percent = hp * 100 / maxHp;
	std::string color = percent > 50 ? Color::GREEN : (percent > 25 ? Color::YELLOW : Color::RED);
	return "[" + color + std::string(filled, '#') + Color::RESET + std::string(width - filled, '-') + "]";
}

#endif /* DISPLAY_H_ */