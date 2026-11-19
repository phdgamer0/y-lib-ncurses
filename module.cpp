// ncurses' TRUE/FALSE clash with y-- token names
#define TRUE N_TRUE
#define FALSE N_FALSE
#include <ncurses.h>
#undef TRUE
#undef FALSE
#undef OK
#include "ylang/vm.hpp"
#include <iostream>

extern "C" void YlangLoadModule(std::shared_ptr<Env> env, const std::vector<std::string> &symbols) {
    auto moduleNamespace = std::make_shared<ClassObject>("Ncurses");
		moduleNamespace->mro.push_back(moduleNamespace.get());
		auto define = [&](string name, NativeFunc f) {
			moduleNamespace->staticFields[name] = Value::Native(f);
			if (symbols.size() == 1 && symbols[0] == "*") {
				env->set(name, Value::Native(f), true);
				return;
			}
			for (const auto &s : symbols)
				if (s == name) {
					env->set(name, Value::Native(f), true);
					break;
				}
		};
		env->set("COLOR_BLACK", Value::Int(COLOR_BLACK), true, true);
		env->set("COLOR_RED", Value::Int(COLOR_RED), true, true);
		env->set("COLOR_GREEN", Value::Int(COLOR_GREEN), true, true);
		env->set("COLOR_YELLOW", Value::Int(COLOR_YELLOW), true, true);
		env->set("COLOR_BLUE", Value::Int(COLOR_BLUE), true, true);
		env->set("COLOR_MAGENTA", Value::Int(COLOR_MAGENTA), true, true);
		env->set("COLOR_CYAN", Value::Int(COLOR_CYAN), true, true);
		env->set("COLOR_WHITE", Value::Int(COLOR_WHITE), true, true);
		env->set("A_NORMAL", Value::Int(A_NORMAL), true, true);
		env->set("A_BOLD", Value::Int(A_BOLD), true, true);
		env->set("A_UNDERLINE", Value::Int(A_UNDERLINE), true, true);
		env->set("A_REVERSE", Value::Int(A_REVERSE), true, true);
		env->set("A_BLINK", Value::Int(A_BLINK), true, true);

		define("initscr", [](const vector<Value> &args, int l, int c) {
			setlocale(LC_ALL, "");
			WINDOW* win = initscr();
			cbreak();
			noecho();
			keypad(stdscr, true);
			return Value::Int((long long)win);
		});
		define("endwin", [](const vector<Value> &args, int l, int c) {
			endwin();
			return Value::None();
		});
		define("printw", [](const vector<Value> &args, int l, int c) {
			if (args.size() != 1)
				throw ArgumentError("printw(string)", l, c);
			printw("%s", args[0].asString().c_str());
			return Value::None();
		});
		define("getmaxy", [](const vector<Value> &args, int l, int c) {
			return Value::Int(getmaxy(stdscr));
		});
		define("getmaxx", [](const vector<Value> &args, int l, int c) {
			return Value::Int(getmaxx(stdscr));
		});
		define("getyx", [](const vector<Value> &args, int l, int c) {
			int y, x;
			getyx(stdscr, y, x);
			return Value::List({Value::Int(y), Value::Int(x)});
		});
		define("mvprintw", [](const vector<Value> &args, int l, int c) {
			if (args.size() != 3)
				throw ArgumentError("mvprintw(y, x, string)", l, c);
			mvprintw((int)args[0].asInt(), (int)args[1].asInt(), "%s", args[2].asString().c_str());
			return Value::None();
		});
		define("mvwprintw", [](const vector<Value> &args, int l, int c) {
			if (args.size() != 4)
				throw ArgumentError("mvwprintw(win, y, x, string)", l, c);
			mvwprintw((WINDOW*)(long long)args[0].asInt(), (int)args[1].asInt(), (int)args[2].asInt(), "%s", args[3].asString().c_str());
			return Value::None();
		});
		define("wprintw", [](const vector<Value> &args, int l, int c) {
			if (args.size() != 2)
				throw ArgumentError("wprintw(win, string)", l, c);
			wprintw((WINDOW*)(long long)args[0].asInt(), "%s", args[1].asString().c_str());
			return Value::None();
		});

		// --- AUTO-GENERATED NCURSES BINDINGS ---
		define("addnstr", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 2) throw ArgumentError("addnstr expects 2 arguments", l, c);
			return Value::Int(addnstr(args[0].asString().c_str(), (int)args[1].asInt()));
		});
		define("attroff", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 1) throw ArgumentError("attroff expects 1 arguments", l, c);
			return Value::Int(attroff((NCURSES_ATTR_T)args[0].asInt()));
		});
		define("attron", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 1) throw ArgumentError("attron expects 1 arguments", l, c);
			return Value::Int(attron((NCURSES_ATTR_T)args[0].asInt()));
		});
		define("attrset", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 1) throw ArgumentError("attrset expects 1 arguments", l, c);
			return Value::Int(attrset((NCURSES_ATTR_T)args[0].asInt()));
		});
		define("baudrate", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 0) throw ArgumentError("baudrate expects 0 arguments", l, c);
			return Value::Int(baudrate());
		});
		define("beep", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 0) throw ArgumentError("beep expects 0 arguments", l, c);
			return Value::Int(beep());
		});
		define("bkgd", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 1) throw ArgumentError("bkgd expects 1 arguments", l, c);
			return Value::Int(bkgd((chtype)args[0].asInt()));
		});
		define("bkgdset", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 1) throw ArgumentError("bkgdset expects 1 arguments", l, c);
			bkgdset((chtype)args[0].asInt());
			return Value::None();
		});
		define("border", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 8) throw ArgumentError("border expects 8 arguments", l, c);
			return Value::Int(border((chtype)args[0].asInt(), (chtype)args[1].asInt(), (chtype)args[2].asInt(), (chtype)args[3].asInt(), (chtype)args[4].asInt(), (chtype)args[5].asInt(), (chtype)args[6].asInt(), (chtype)args[7].asInt()));
		});
		define("box", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 3) throw ArgumentError("box expects 3 arguments", l, c);
			return Value::Int(box((WINDOW *)(long long)args[0].asInt(), (chtype)args[1].asInt(), (chtype)args[2].asInt()));
		});
		define("can_change_color", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 0) throw ArgumentError("can_change_color expects 0 arguments", l, c);
			return Value::Bool(can_change_color());
		});
		define("cbreak", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 0) throw ArgumentError("cbreak expects 0 arguments", l, c);
			return Value::Int(cbreak());
		});
		define("clear", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 0) throw ArgumentError("clear expects 0 arguments", l, c);
			return Value::Int(clear());
		});
		define("clearok", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 2) throw ArgumentError("clearok expects 2 arguments", l, c);
			return Value::Int(clearok((WINDOW *)(long long)args[0].asInt(), args[1].asBool()));
		});
		define("clrtobot", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 0) throw ArgumentError("clrtobot expects 0 arguments", l, c);
			return Value::Int(clrtobot());
		});
		define("clrtoeol", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 0) throw ArgumentError("clrtoeol expects 0 arguments", l, c);
			return Value::Int(clrtoeol());
		});
		define("COLOR_PAIR", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 1) throw ArgumentError("COLOR_PAIR expects 1 arguments", l, c);
			return Value::Int(COLOR_PAIR((int)args[0].asInt()));
		});
		define("curs_set", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 1) throw ArgumentError("curs_set expects 1 arguments", l, c);
			return Value::Int(curs_set((int)args[0].asInt()));
		});
		define("def_prog_mode", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 0) throw ArgumentError("def_prog_mode expects 0 arguments", l, c);
			return Value::Int(def_prog_mode());
		});
		define("def_shell_mode", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 0) throw ArgumentError("def_shell_mode expects 0 arguments", l, c);
			return Value::Int(def_shell_mode());
		});
		define("delay_output", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 1) throw ArgumentError("delay_output expects 1 arguments", l, c);
			return Value::Int(delay_output((int)args[0].asInt()));
		});
		define("delch", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 0) throw ArgumentError("delch expects 0 arguments", l, c);
			return Value::Int(delch());
		});
		define("delwin", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 1) throw ArgumentError("delwin expects 1 arguments", l, c);
			return Value::Int(delwin((WINDOW *)(long long)args[0].asInt()));
		});
		define("deleteln", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 0) throw ArgumentError("deleteln expects 0 arguments", l, c);
			return Value::Int(deleteln());
		});
		define("derwin", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 5) throw ArgumentError("derwin expects 5 arguments", l, c);
			return Value::Int((long long)derwin((WINDOW *)(long long)args[0].asInt(), (int)args[1].asInt(), (int)args[2].asInt(), (int)args[3].asInt(), (int)args[4].asInt()));
		});
		define("doupdate", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 0) throw ArgumentError("doupdate expects 0 arguments", l, c);
			return Value::Int(doupdate());
		});
		define("dupwin", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 1) throw ArgumentError("dupwin expects 1 arguments", l, c);
			return Value::Int((long long)dupwin((WINDOW *)(long long)args[0].asInt()));
		});
		define("echo", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 0) throw ArgumentError("echo expects 0 arguments", l, c);
			return Value::Int(echo());
		});
		define("erase", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 0) throw ArgumentError("erase expects 0 arguments", l, c);
			return Value::Int(erase());
		});
		define("endwin", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 0) throw ArgumentError("endwin expects 0 arguments", l, c);
			return Value::Int(endwin());
		});
		define("filter", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 0) throw ArgumentError("filter expects 0 arguments", l, c);
			filter();
			return Value::None();
		});
		define("flash", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 0) throw ArgumentError("flash expects 0 arguments", l, c);
			return Value::Int(flash());
		});
		define("flushinp", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 0) throw ArgumentError("flushinp expects 0 arguments", l, c);
			return Value::Int(flushinp());
		});
		define("getbkgd", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 1) throw ArgumentError("getbkgd expects 1 arguments", l, c);
			return Value::Int(getbkgd((WINDOW *)(long long)args[0].asInt()));
		});
		define("getch", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 0) throw ArgumentError("getch expects 0 arguments", l, c);
			return Value::Int(getch());
		});
		define("getnstr", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 2) throw ArgumentError("getnstr expects 2 arguments", l, c);
			return Value::Int(getnstr((char *)args[0].asString().c_str(), (int)args[1].asInt()));
		});
		define("getstr", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 1) throw ArgumentError("getstr expects 1 arguments", l, c);
			return Value::Int(getstr((char *)args[0].asString().c_str()));
		});
		define("halfdelay", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 1) throw ArgumentError("halfdelay expects 1 arguments", l, c);
			return Value::Int(halfdelay((int)args[0].asInt()));
		});
		define("has_colors", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 0) throw ArgumentError("has_colors expects 0 arguments", l, c);
			return Value::Bool(has_colors());
		});
		define("has_ic", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 0) throw ArgumentError("has_ic expects 0 arguments", l, c);
			return Value::Bool(has_ic());
		});
		define("has_il", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 0) throw ArgumentError("has_il expects 0 arguments", l, c);
			return Value::Bool(has_il());
		});
		define("hline", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 2) throw ArgumentError("hline expects 2 arguments", l, c);
			return Value::Int(hline((chtype)args[0].asInt(), (int)args[1].asInt()));
		});
		define("idcok", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 2) throw ArgumentError("idcok expects 2 arguments", l, c);
			idcok((WINDOW *)(long long)args[0].asInt(), args[1].asBool());
			return Value::None();
		});
		define("idlok", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 2) throw ArgumentError("idlok expects 2 arguments", l, c);
			return Value::Int(idlok((WINDOW *)(long long)args[0].asInt(), args[1].asBool()));
		});
		define("immedok", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 2) throw ArgumentError("immedok expects 2 arguments", l, c);
			immedok((WINDOW *)(long long)args[0].asInt(), args[1].asBool());
			return Value::None();
		});
		define("inch", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 0) throw ArgumentError("inch expects 0 arguments", l, c);
			return Value::Int(inch());
		});
		define("initscr", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 0) throw ArgumentError("initscr expects 0 arguments", l, c);
			return Value::Int((long long)initscr());
		});
		define("init_color", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 4) throw ArgumentError("init_color expects 4 arguments", l, c);
			return Value::Int(init_color((NCURSES_COLOR_T)args[0].asInt(), (NCURSES_COLOR_T)args[1].asInt(), (NCURSES_COLOR_T)args[2].asInt(), (NCURSES_COLOR_T)args[3].asInt()));
		});
		define("init_pair", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 3) throw ArgumentError("init_pair expects 3 arguments", l, c);
			return Value::Int(init_pair((NCURSES_PAIRS_T)args[0].asInt(), (NCURSES_COLOR_T)args[1].asInt(), (NCURSES_COLOR_T)args[2].asInt()));
		});
		define("innstr", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 2) throw ArgumentError("innstr expects 2 arguments", l, c);
			return Value::Int(innstr((char *)args[0].asString().c_str(), (int)args[1].asInt()));
		});
		define("insch", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 1) throw ArgumentError("insch expects 1 arguments", l, c);
			return Value::Int(insch((chtype)args[0].asInt()));
		});
		define("insdelln", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 1) throw ArgumentError("insdelln expects 1 arguments", l, c);
			return Value::Int(insdelln((int)args[0].asInt()));
		});
		define("insertln", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 0) throw ArgumentError("insertln expects 0 arguments", l, c);
			return Value::Int(insertln());
		});
		define("insnstr", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 2) throw ArgumentError("insnstr expects 2 arguments", l, c);
			return Value::Int(insnstr(args[0].asString().c_str(), (int)args[1].asInt()));
		});
		define("insstr", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 1) throw ArgumentError("insstr expects 1 arguments", l, c);
			return Value::Int(insstr(args[0].asString().c_str()));
		});
		define("instr", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 1) throw ArgumentError("instr expects 1 arguments", l, c);
			return Value::Int(instr((char *)args[0].asString().c_str()));
		});
		define("intrflush", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 2) throw ArgumentError("intrflush expects 2 arguments", l, c);
			return Value::Int(intrflush((WINDOW *)(long long)args[0].asInt(), args[1].asBool()));
		});
		define("isendwin", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 0) throw ArgumentError("isendwin expects 0 arguments", l, c);
			return Value::Bool(isendwin());
		});
		define("is_linetouched", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 2) throw ArgumentError("is_linetouched expects 2 arguments", l, c);
			return Value::Bool(is_linetouched((WINDOW *)(long long)args[0].asInt(), (int)args[1].asInt()));
		});
		define("is_wintouched", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 1) throw ArgumentError("is_wintouched expects 1 arguments", l, c);
			return Value::Bool(is_wintouched((WINDOW *)(long long)args[0].asInt()));
		});
		define("keypad", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 2) throw ArgumentError("keypad expects 2 arguments", l, c);
			return Value::Int(keypad((WINDOW *)(long long)args[0].asInt(), args[1].asBool()));
		});
		define("leaveok", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 2) throw ArgumentError("leaveok expects 2 arguments", l, c);
			return Value::Int(leaveok((WINDOW *)(long long)args[0].asInt(), args[1].asBool()));
		});
		define("longname", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 0) throw ArgumentError("longname expects 0 arguments", l, c);
			return Value::String(longname());
		});
		define("meta", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 2) throw ArgumentError("meta expects 2 arguments", l, c);
			return Value::Int(meta((WINDOW *)(long long)args[0].asInt(), args[1].asBool()));
		});
		define("move", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 2) throw ArgumentError("move expects 2 arguments", l, c);
			return Value::Int(move((int)args[0].asInt(), (int)args[1].asInt()));
		});
		define("mvaddnstr", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 4) throw ArgumentError("mvaddnstr expects 4 arguments", l, c);
			return Value::Int(mvaddnstr((int)args[0].asInt(), (int)args[1].asInt(), args[2].asString().c_str(), (int)args[3].asInt()));
		});
		define("mvaddstr", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 3) throw ArgumentError("mvaddstr expects 3 arguments", l, c);
			return Value::Int(mvaddstr((int)args[0].asInt(), (int)args[1].asInt(), args[2].asString().c_str()));
		});
		define("mvcur", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 4) throw ArgumentError("mvcur expects 4 arguments", l, c);
			return Value::Int(mvcur((int)args[0].asInt(), (int)args[1].asInt(), (int)args[2].asInt(), (int)args[3].asInt()));
		});
		define("mvdelch", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 2) throw ArgumentError("mvdelch expects 2 arguments", l, c);
			return Value::Int(mvdelch((int)args[0].asInt(), (int)args[1].asInt()));
		});
		define("mvderwin", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 3) throw ArgumentError("mvderwin expects 3 arguments", l, c);
			return Value::Int(mvderwin((WINDOW *)(long long)args[0].asInt(), (int)args[1].asInt(), (int)args[2].asInt()));
		});
		define("mvgetch", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 2) throw ArgumentError("mvgetch expects 2 arguments", l, c);
			return Value::Int(mvgetch((int)args[0].asInt(), (int)args[1].asInt()));
		});
		define("mvgetnstr", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 4) throw ArgumentError("mvgetnstr expects 4 arguments", l, c);
			return Value::Int(mvgetnstr((int)args[0].asInt(), (int)args[1].asInt(), (char *)args[2].asString().c_str(), (int)args[3].asInt()));
		});
		define("mvgetstr", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 3) throw ArgumentError("mvgetstr expects 3 arguments", l, c);
			return Value::Int(mvgetstr((int)args[0].asInt(), (int)args[1].asInt(), (char *)args[2].asString().c_str()));
		});
		define("mvhline", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 4) throw ArgumentError("mvhline expects 4 arguments", l, c);
			return Value::Int(mvhline((int)args[0].asInt(), (int)args[1].asInt(), (chtype)args[2].asInt(), (int)args[3].asInt()));
		});
		define("mvinch", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 2) throw ArgumentError("mvinch expects 2 arguments", l, c);
			return Value::Int(mvinch((int)args[0].asInt(), (int)args[1].asInt()));
		});
		define("mvinnstr", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 4) throw ArgumentError("mvinnstr expects 4 arguments", l, c);
			return Value::Int(mvinnstr((int)args[0].asInt(), (int)args[1].asInt(), (char *)args[2].asString().c_str(), (int)args[3].asInt()));
		});
		define("mvinsch", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 3) throw ArgumentError("mvinsch expects 3 arguments", l, c);
			return Value::Int(mvinsch((int)args[0].asInt(), (int)args[1].asInt(), (chtype)args[2].asInt()));
		});
		define("mvinsnstr", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 4) throw ArgumentError("mvinsnstr expects 4 arguments", l, c);
			return Value::Int(mvinsnstr((int)args[0].asInt(), (int)args[1].asInt(), args[2].asString().c_str(), (int)args[3].asInt()));
		});
		define("mvinsstr", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 3) throw ArgumentError("mvinsstr expects 3 arguments", l, c);
			return Value::Int(mvinsstr((int)args[0].asInt(), (int)args[1].asInt(), args[2].asString().c_str()));
		});
		define("mvinstr", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 3) throw ArgumentError("mvinstr expects 3 arguments", l, c);
			return Value::Int(mvinstr((int)args[0].asInt(), (int)args[1].asInt(), (char *)args[2].asString().c_str()));
		});
		define("mvvline", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 4) throw ArgumentError("mvvline expects 4 arguments", l, c);
			return Value::Int(mvvline((int)args[0].asInt(), (int)args[1].asInt(), (chtype)args[2].asInt(), (int)args[3].asInt()));
		});
		define("mvwaddnstr", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 5) throw ArgumentError("mvwaddnstr expects 5 arguments", l, c);
			return Value::Int(mvwaddnstr((WINDOW *)(long long)args[0].asInt(), (int)args[1].asInt(), (int)args[2].asInt(), args[3].asString().c_str(), (int)args[4].asInt()));
		});
		define("mvwaddstr", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 4) throw ArgumentError("mvwaddstr expects 4 arguments", l, c);
			return Value::Int(mvwaddstr((WINDOW *)(long long)args[0].asInt(), (int)args[1].asInt(), (int)args[2].asInt(), args[3].asString().c_str()));
		});
		define("mvwdelch", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 3) throw ArgumentError("mvwdelch expects 3 arguments", l, c);
			return Value::Int(mvwdelch((WINDOW *)(long long)args[0].asInt(), (int)args[1].asInt(), (int)args[2].asInt()));
		});
		define("mvwgetch", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 3) throw ArgumentError("mvwgetch expects 3 arguments", l, c);
			return Value::Int(mvwgetch((WINDOW *)(long long)args[0].asInt(), (int)args[1].asInt(), (int)args[2].asInt()));
		});
		define("mvwgetnstr", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 5) throw ArgumentError("mvwgetnstr expects 5 arguments", l, c);
			return Value::Int(mvwgetnstr((WINDOW *)(long long)args[0].asInt(), (int)args[1].asInt(), (int)args[2].asInt(), (char *)args[3].asString().c_str(), (int)args[4].asInt()));
		});
		define("mvwgetstr", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 4) throw ArgumentError("mvwgetstr expects 4 arguments", l, c);
			return Value::Int(mvwgetstr((WINDOW *)(long long)args[0].asInt(), (int)args[1].asInt(), (int)args[2].asInt(), (char *)args[3].asString().c_str()));
		});
		define("mvwhline", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 5) throw ArgumentError("mvwhline expects 5 arguments", l, c);
			return Value::Int(mvwhline((WINDOW *)(long long)args[0].asInt(), (int)args[1].asInt(), (int)args[2].asInt(), (chtype)args[3].asInt(), (int)args[4].asInt()));
		});
		define("mvwin", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 3) throw ArgumentError("mvwin expects 3 arguments", l, c);
			return Value::Int(mvwin((WINDOW *)(long long)args[0].asInt(), (int)args[1].asInt(), (int)args[2].asInt()));
		});
		define("mvwinch", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 3) throw ArgumentError("mvwinch expects 3 arguments", l, c);
			return Value::Int(mvwinch((WINDOW *)(long long)args[0].asInt(), (int)args[1].asInt(), (int)args[2].asInt()));
		});
		define("mvwinnstr", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 5) throw ArgumentError("mvwinnstr expects 5 arguments", l, c);
			return Value::Int(mvwinnstr((WINDOW *)(long long)args[0].asInt(), (int)args[1].asInt(), (int)args[2].asInt(), (char *)args[3].asString().c_str(), (int)args[4].asInt()));
		});
		define("mvwinsch", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 4) throw ArgumentError("mvwinsch expects 4 arguments", l, c);
			return Value::Int(mvwinsch((WINDOW *)(long long)args[0].asInt(), (int)args[1].asInt(), (int)args[2].asInt(), (chtype)args[3].asInt()));
		});
		define("mvwinsnstr", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 5) throw ArgumentError("mvwinsnstr expects 5 arguments", l, c);
			return Value::Int(mvwinsnstr((WINDOW *)(long long)args[0].asInt(), (int)args[1].asInt(), (int)args[2].asInt(), args[3].asString().c_str(), (int)args[4].asInt()));
		});
		define("mvwinsstr", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 4) throw ArgumentError("mvwinsstr expects 4 arguments", l, c);
			return Value::Int(mvwinsstr((WINDOW *)(long long)args[0].asInt(), (int)args[1].asInt(), (int)args[2].asInt(), args[3].asString().c_str()));
		});
		define("mvwinstr", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 4) throw ArgumentError("mvwinstr expects 4 arguments", l, c);
			return Value::Int(mvwinstr((WINDOW *)(long long)args[0].asInt(), (int)args[1].asInt(), (int)args[2].asInt(), (char *)args[3].asString().c_str()));
		});
		define("mvwvline", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 5) throw ArgumentError("mvwvline expects 5 arguments", l, c);
			return Value::Int(mvwvline((WINDOW *)(long long)args[0].asInt(), (int)args[1].asInt(), (int)args[2].asInt(), (chtype)args[3].asInt(), (int)args[4].asInt()));
		});
		define("napms", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 1) throw ArgumentError("napms expects 1 arguments", l, c);
			return Value::Int(napms((int)args[0].asInt()));
		});
		define("newpad", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 2) throw ArgumentError("newpad expects 2 arguments", l, c);
			return Value::Int((long long)newpad((int)args[0].asInt(), (int)args[1].asInt()));
		});
		define("newwin", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 4) throw ArgumentError("newwin expects 4 arguments", l, c);
			return Value::Int((long long)newwin((int)args[0].asInt(), (int)args[1].asInt(), (int)args[2].asInt(), (int)args[3].asInt()));
		});
		define("nl", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 0) throw ArgumentError("nl expects 0 arguments", l, c);
			return Value::Int(nl());
		});
		define("nocbreak", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 0) throw ArgumentError("nocbreak expects 0 arguments", l, c);
			return Value::Int(nocbreak());
		});
		define("nodelay", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 2) throw ArgumentError("nodelay expects 2 arguments", l, c);
			return Value::Int(nodelay((WINDOW *)(long long)args[0].asInt(), args[1].asBool()));
		});
		define("noecho", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 0) throw ArgumentError("noecho expects 0 arguments", l, c);
			return Value::Int(noecho());
		});
		define("nonl", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 0) throw ArgumentError("nonl expects 0 arguments", l, c);
			return Value::Int(nonl());
		});
		define("noqiflush", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 0) throw ArgumentError("noqiflush expects 0 arguments", l, c);
			noqiflush();
			return Value::None();
		});
		define("noraw", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 0) throw ArgumentError("noraw expects 0 arguments", l, c);
			return Value::Int(noraw());
		});
		define("notimeout", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 2) throw ArgumentError("notimeout expects 2 arguments", l, c);
			return Value::Int(notimeout((WINDOW *)(long long)args[0].asInt(), args[1].asBool()));
		});
		define("PAIR_NUMBER", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 1) throw ArgumentError("PAIR_NUMBER expects 1 arguments", l, c);
			return Value::Int(PAIR_NUMBER((int)args[0].asInt()));
		});
		define("prefresh", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 7) throw ArgumentError("prefresh expects 7 arguments", l, c);
			return Value::Int(prefresh((WINDOW *)(long long)args[0].asInt(), (int)args[1].asInt(), (int)args[2].asInt(), (int)args[3].asInt(), (int)args[4].asInt(), (int)args[5].asInt(), (int)args[6].asInt()));
		});
		define("qiflush", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 0) throw ArgumentError("qiflush expects 0 arguments", l, c);
			qiflush();
			return Value::None();
		});
		define("raw", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 0) throw ArgumentError("raw expects 0 arguments", l, c);
			return Value::Int(raw());
		});
		define("redrawwin", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 1) throw ArgumentError("redrawwin expects 1 arguments", l, c);
			return Value::Int(redrawwin((WINDOW *)(long long)args[0].asInt()));
		});
		define("refresh", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 0) throw ArgumentError("refresh expects 0 arguments", l, c);
			return Value::Int(refresh());
		});
		define("resetty", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 0) throw ArgumentError("resetty expects 0 arguments", l, c);
			return Value::Int(resetty());
		});
		define("reset_prog_mode", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 0) throw ArgumentError("reset_prog_mode expects 0 arguments", l, c);
			return Value::Int(reset_prog_mode());
		});
		define("reset_shell_mode", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 0) throw ArgumentError("reset_shell_mode expects 0 arguments", l, c);
			return Value::Int(reset_shell_mode());
		});
		define("savetty", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 0) throw ArgumentError("savetty expects 0 arguments", l, c);
			return Value::Int(savetty());
		});
		define("scr_dump", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 1) throw ArgumentError("scr_dump expects 1 arguments", l, c);
			return Value::Int(scr_dump(args[0].asString().c_str()));
		});
		define("scr_init", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 1) throw ArgumentError("scr_init expects 1 arguments", l, c);
			return Value::Int(scr_init(args[0].asString().c_str()));
		});
		define("scrl", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 1) throw ArgumentError("scrl expects 1 arguments", l, c);
			return Value::Int(scrl((int)args[0].asInt()));
		});
		define("scroll", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 1) throw ArgumentError("scroll expects 1 arguments", l, c);
			return Value::Int(scroll((WINDOW *)(long long)args[0].asInt()));
		});
		define("scrollok", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 2) throw ArgumentError("scrollok expects 2 arguments", l, c);
			return Value::Int(scrollok((WINDOW *)(long long)args[0].asInt(), args[1].asBool()));
		});
		define("scr_restore", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 1) throw ArgumentError("scr_restore expects 1 arguments", l, c);
			return Value::Int(scr_restore(args[0].asString().c_str()));
		});
		define("scr_set", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 1) throw ArgumentError("scr_set expects 1 arguments", l, c);
			return Value::Int(scr_set(args[0].asString().c_str()));
		});
		define("setscrreg", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 2) throw ArgumentError("setscrreg expects 2 arguments", l, c);
			return Value::Int(setscrreg((int)args[0].asInt(), (int)args[1].asInt()));
		});
		define("slk_clear", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 0) throw ArgumentError("slk_clear expects 0 arguments", l, c);
			return Value::Int(slk_clear());
		});
		define("slk_color", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 1) throw ArgumentError("slk_color expects 1 arguments", l, c);
			return Value::Int(slk_color((NCURSES_PAIRS_T)args[0].asInt()));
		});
		define("slk_init", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 1) throw ArgumentError("slk_init expects 1 arguments", l, c);
			return Value::Int(slk_init((int)args[0].asInt()));
		});
		define("slk_label", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 1) throw ArgumentError("slk_label expects 1 arguments", l, c);
			return Value::String(slk_label((int)args[0].asInt()));
		});
		define("slk_noutrefresh", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 0) throw ArgumentError("slk_noutrefresh expects 0 arguments", l, c);
			return Value::Int(slk_noutrefresh());
		});
		define("slk_refresh", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 0) throw ArgumentError("slk_refresh expects 0 arguments", l, c);
			return Value::Int(slk_refresh());
		});
		define("slk_restore", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 0) throw ArgumentError("slk_restore expects 0 arguments", l, c);
			return Value::Int(slk_restore());
		});
		define("slk_set", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 3) throw ArgumentError("slk_set expects 3 arguments", l, c);
			return Value::Int(slk_set((int)args[0].asInt(), args[1].asString().c_str(), (int)args[2].asInt()));
		});
		define("slk_touch", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 0) throw ArgumentError("slk_touch expects 0 arguments", l, c);
			return Value::Int(slk_touch());
		});
		define("standout", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 0) throw ArgumentError("standout expects 0 arguments", l, c);
			return Value::Int(standout());
		});
		define("standend", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 0) throw ArgumentError("standend expects 0 arguments", l, c);
			return Value::Int(standend());
		});
		define("start_color", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 0) throw ArgumentError("start_color expects 0 arguments", l, c);
			return Value::Int(start_color());
		});
		define("subpad", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 5) throw ArgumentError("subpad expects 5 arguments", l, c);
			return Value::Int((long long)subpad((WINDOW *)(long long)args[0].asInt(), (int)args[1].asInt(), (int)args[2].asInt(), (int)args[3].asInt(), (int)args[4].asInt()));
		});
		define("subwin", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 5) throw ArgumentError("subwin expects 5 arguments", l, c);
			return Value::Int((long long)subwin((WINDOW *)(long long)args[0].asInt(), (int)args[1].asInt(), (int)args[2].asInt(), (int)args[3].asInt(), (int)args[4].asInt()));
		});
		define("syncok", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 2) throw ArgumentError("syncok expects 2 arguments", l, c);
			return Value::Int(syncok((WINDOW *)(long long)args[0].asInt(), args[1].asBool()));
		});
		define("termattrs", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 0) throw ArgumentError("termattrs expects 0 arguments", l, c);
			return Value::Int(termattrs());
		});
		define("termname", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 0) throw ArgumentError("termname expects 0 arguments", l, c);
			return Value::String(termname());
		});
		define("timeout", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 1) throw ArgumentError("timeout expects 1 arguments", l, c);
			timeout((int)args[0].asInt());
			return Value::None();
		});
		define("touchline", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 3) throw ArgumentError("touchline expects 3 arguments", l, c);
			return Value::Int(touchline((WINDOW *)(long long)args[0].asInt(), (int)args[1].asInt(), (int)args[2].asInt()));
		});
		define("touchwin", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 1) throw ArgumentError("touchwin expects 1 arguments", l, c);
			return Value::Int(touchwin((WINDOW *)(long long)args[0].asInt()));
		});
		define("typeahead", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 1) throw ArgumentError("typeahead expects 1 arguments", l, c);
			return Value::Int(typeahead((int)args[0].asInt()));
		});
		define("ungetch", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 1) throw ArgumentError("ungetch expects 1 arguments", l, c);
			return Value::Int(ungetch((int)args[0].asInt()));
		});
		define("untouchwin", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 1) throw ArgumentError("untouchwin expects 1 arguments", l, c);
			return Value::Int(untouchwin((WINDOW *)(long long)args[0].asInt()));
		});
		define("use_env", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 1) throw ArgumentError("use_env expects 1 arguments", l, c);
			use_env(args[0].asBool());
			return Value::None();
		});
		define("use_tioctl", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 1) throw ArgumentError("use_tioctl expects 1 arguments", l, c);
			use_tioctl(args[0].asBool());
			return Value::None();
		});
		define("vidattr", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 1) throw ArgumentError("vidattr expects 1 arguments", l, c);
			return Value::Int(vidattr((chtype)args[0].asInt()));
		});
		define("vline", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 2) throw ArgumentError("vline expects 2 arguments", l, c);
			return Value::Int(vline((chtype)args[0].asInt(), (int)args[1].asInt()));
		});
		define("waddnstr", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 3) throw ArgumentError("waddnstr expects 3 arguments", l, c);
			return Value::Int(waddnstr((WINDOW *)(long long)args[0].asInt(), args[1].asString().c_str(), (int)args[2].asInt()));
		});
		define("waddstr", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 2) throw ArgumentError("waddstr expects 2 arguments", l, c);
			return Value::Int(waddstr((WINDOW *)(long long)args[0].asInt(), args[1].asString().c_str()));
		});
		define("wattron", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 2) throw ArgumentError("wattron expects 2 arguments", l, c);
			return Value::Int(wattron((WINDOW *)(long long)args[0].asInt(), (int)args[1].asInt()));
		});
		define("wattroff", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 2) throw ArgumentError("wattroff expects 2 arguments", l, c);
			return Value::Int(wattroff((WINDOW *)(long long)args[0].asInt(), (int)args[1].asInt()));
		});
		define("wattrset", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 2) throw ArgumentError("wattrset expects 2 arguments", l, c);
			return Value::Int(wattrset((WINDOW *)(long long)args[0].asInt(), (int)args[1].asInt()));
		});
		define("wbkgd", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 2) throw ArgumentError("wbkgd expects 2 arguments", l, c);
			return Value::Int(wbkgd((WINDOW *)(long long)args[0].asInt(), (chtype)args[1].asInt()));
		});
		define("wbkgdset", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 2) throw ArgumentError("wbkgdset expects 2 arguments", l, c);
			wbkgdset((WINDOW *)(long long)args[0].asInt(), (chtype)args[1].asInt());
			return Value::None();
		});
		define("wborder", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 9) throw ArgumentError("wborder expects 9 arguments", l, c);
			return Value::Int(wborder((WINDOW *)(long long)args[0].asInt(), (chtype)args[1].asInt(), (chtype)args[2].asInt(), (chtype)args[3].asInt(), (chtype)args[4].asInt(), (chtype)args[5].asInt(), (chtype)args[6].asInt(), (chtype)args[7].asInt(), (chtype)args[8].asInt()));
		});
		define("wclear", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 1) throw ArgumentError("wclear expects 1 arguments", l, c);
			return Value::Int(wclear((WINDOW *)(long long)args[0].asInt()));
		});
		define("wclrtobot", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 1) throw ArgumentError("wclrtobot expects 1 arguments", l, c);
			return Value::Int(wclrtobot((WINDOW *)(long long)args[0].asInt()));
		});
		define("wclrtoeol", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 1) throw ArgumentError("wclrtoeol expects 1 arguments", l, c);
			return Value::Int(wclrtoeol((WINDOW *)(long long)args[0].asInt()));
		});
		define("wcursyncup", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 1) throw ArgumentError("wcursyncup expects 1 arguments", l, c);
			wcursyncup((WINDOW *)(long long)args[0].asInt());
			return Value::None();
		});
		define("wdelch", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 1) throw ArgumentError("wdelch expects 1 arguments", l, c);
			return Value::Int(wdelch((WINDOW *)(long long)args[0].asInt()));
		});
		define("wdeleteln", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 1) throw ArgumentError("wdeleteln expects 1 arguments", l, c);
			return Value::Int(wdeleteln((WINDOW *)(long long)args[0].asInt()));
		});
		define("werase", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 1) throw ArgumentError("werase expects 1 arguments", l, c);
			return Value::Int(werase((WINDOW *)(long long)args[0].asInt()));
		});
		define("wgetch", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 1) throw ArgumentError("wgetch expects 1 arguments", l, c);
			return Value::Int(wgetch((WINDOW *)(long long)args[0].asInt()));
		});
		define("wgetnstr", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 3) throw ArgumentError("wgetnstr expects 3 arguments", l, c);
			return Value::Int(wgetnstr((WINDOW *)(long long)args[0].asInt(), (char *)args[1].asString().c_str(), (int)args[2].asInt()));
		});
		define("wgetstr", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 2) throw ArgumentError("wgetstr expects 2 arguments", l, c);
			return Value::Int(wgetstr((WINDOW *)(long long)args[0].asInt(), (char *)args[1].asString().c_str()));
		});
		define("whline", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 3) throw ArgumentError("whline expects 3 arguments", l, c);
			return Value::Int(whline((WINDOW *)(long long)args[0].asInt(), (chtype)args[1].asInt(), (int)args[2].asInt()));
		});
		define("winch", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 1) throw ArgumentError("winch expects 1 arguments", l, c);
			return Value::Int(winch((WINDOW *)(long long)args[0].asInt()));
		});
		define("winnstr", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 3) throw ArgumentError("winnstr expects 3 arguments", l, c);
			return Value::Int(winnstr((WINDOW *)(long long)args[0].asInt(), (char *)args[1].asString().c_str(), (int)args[2].asInt()));
		});
		define("winsch", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 2) throw ArgumentError("winsch expects 2 arguments", l, c);
			return Value::Int(winsch((WINDOW *)(long long)args[0].asInt(), (chtype)args[1].asInt()));
		});
		define("winsdelln", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 2) throw ArgumentError("winsdelln expects 2 arguments", l, c);
			return Value::Int(winsdelln((WINDOW *)(long long)args[0].asInt(), (int)args[1].asInt()));
		});
		define("winsertln", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 1) throw ArgumentError("winsertln expects 1 arguments", l, c);
			return Value::Int(winsertln((WINDOW *)(long long)args[0].asInt()));
		});
		define("winsnstr", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 3) throw ArgumentError("winsnstr expects 3 arguments", l, c);
			return Value::Int(winsnstr((WINDOW *)(long long)args[0].asInt(), args[1].asString().c_str(), (int)args[2].asInt()));
		});
		define("winsstr", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 2) throw ArgumentError("winsstr expects 2 arguments", l, c);
			return Value::Int(winsstr((WINDOW *)(long long)args[0].asInt(), args[1].asString().c_str()));
		});
		define("winstr", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 2) throw ArgumentError("winstr expects 2 arguments", l, c);
			return Value::Int(winstr((WINDOW *)(long long)args[0].asInt(), (char *)args[1].asString().c_str()));
		});
		define("wmove", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 3) throw ArgumentError("wmove expects 3 arguments", l, c);
			return Value::Int(wmove((WINDOW *)(long long)args[0].asInt(), (int)args[1].asInt(), (int)args[2].asInt()));
		});
		define("wnoutrefresh", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 1) throw ArgumentError("wnoutrefresh expects 1 arguments", l, c);
			return Value::Int(wnoutrefresh((WINDOW *)(long long)args[0].asInt()));
		});
		define("wredrawln", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 3) throw ArgumentError("wredrawln expects 3 arguments", l, c);
			return Value::Int(wredrawln((WINDOW *)(long long)args[0].asInt(), (int)args[1].asInt(), (int)args[2].asInt()));
		});
		define("wrefresh", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 1) throw ArgumentError("wrefresh expects 1 arguments", l, c);
			return Value::Int(wrefresh((WINDOW *)(long long)args[0].asInt()));
		});
		define("wscrl", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 2) throw ArgumentError("wscrl expects 2 arguments", l, c);
			return Value::Int(wscrl((WINDOW *)(long long)args[0].asInt(), (int)args[1].asInt()));
		});
		define("wsetscrreg", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 3) throw ArgumentError("wsetscrreg expects 3 arguments", l, c);
			return Value::Int(wsetscrreg((WINDOW *)(long long)args[0].asInt(), (int)args[1].asInt(), (int)args[2].asInt()));
		});
		define("wstandout", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 1) throw ArgumentError("wstandout expects 1 arguments", l, c);
			return Value::Int(wstandout((WINDOW *)(long long)args[0].asInt()));
		});
		define("wstandend", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 1) throw ArgumentError("wstandend expects 1 arguments", l, c);
			return Value::Int(wstandend((WINDOW *)(long long)args[0].asInt()));
		});
		define("wsyncdown", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 1) throw ArgumentError("wsyncdown expects 1 arguments", l, c);
			wsyncdown((WINDOW *)(long long)args[0].asInt());
			return Value::None();
		});
		define("wsyncup", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 1) throw ArgumentError("wsyncup expects 1 arguments", l, c);
			wsyncup((WINDOW *)(long long)args[0].asInt());
			return Value::None();
		});
		define("wtimeout", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 2) throw ArgumentError("wtimeout expects 2 arguments", l, c);
			wtimeout((WINDOW *)(long long)args[0].asInt(), (int)args[1].asInt());
			return Value::None();
		});
		define("wtouchln", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 4) throw ArgumentError("wtouchln expects 4 arguments", l, c);
			return Value::Int(wtouchln((WINDOW *)(long long)args[0].asInt(), (int)args[1].asInt(), (int)args[2].asInt(), (int)args[3].asInt()));
		});
		define("wvline", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 3) throw ArgumentError("wvline expects 3 arguments", l, c);
			return Value::Int(wvline((WINDOW *)(long long)args[0].asInt(), (chtype)args[1].asInt(), (int)args[2].asInt()));
		});
		define("tigetflag", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 1) throw ArgumentError("tigetflag expects 1 arguments", l, c);
			return Value::Int(tigetflag(args[0].asString().c_str()));
		});
		define("tigetnum", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 1) throw ArgumentError("tigetnum expects 1 arguments", l, c);
			return Value::Int(tigetnum(args[0].asString().c_str()));
		});
		define("tigetstr", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 1) throw ArgumentError("tigetstr expects 1 arguments", l, c);
			return Value::String(tigetstr(args[0].asString().c_str()));
		});
		define("putp", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 1) throw ArgumentError("putp expects 1 arguments", l, c);
			return Value::Int(putp(args[0].asString().c_str()));
		});
		define("assume_default_colors", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 2) throw ArgumentError("assume_default_colors expects 2 arguments", l, c);
			return Value::Int(assume_default_colors((int)args[0].asInt(), (int)args[1].asInt()));
		});
		define("curses_version", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 0) throw ArgumentError("curses_version expects 0 arguments", l, c);
			return Value::String(curses_version());
		});
		define("define_key", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 2) throw ArgumentError("define_key expects 2 arguments", l, c);
			return Value::Int(define_key(args[0].asString().c_str(), (int)args[1].asInt()));
		});
		define("get_escdelay", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 0) throw ArgumentError("get_escdelay expects 0 arguments", l, c);
			return Value::Int(get_escdelay());
		});
		define("is_cbreak", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 0) throw ArgumentError("is_cbreak expects 0 arguments", l, c);
			return Value::Int(is_cbreak());
		});
		define("is_echo", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 0) throw ArgumentError("is_echo expects 0 arguments", l, c);
			return Value::Int(is_echo());
		});
		define("is_nl", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 0) throw ArgumentError("is_nl expects 0 arguments", l, c);
			return Value::Int(is_nl());
		});
		define("is_raw", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 0) throw ArgumentError("is_raw expects 0 arguments", l, c);
			return Value::Int(is_raw());
		});
		define("is_term_resized", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 2) throw ArgumentError("is_term_resized expects 2 arguments", l, c);
			return Value::Bool(is_term_resized((int)args[0].asInt(), (int)args[1].asInt()));
		});
		define("key_defined", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 1) throw ArgumentError("key_defined expects 1 arguments", l, c);
			return Value::Int(key_defined(args[0].asString().c_str()));
		});
		define("keybound", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 2) throw ArgumentError("keybound expects 2 arguments", l, c);
			return Value::String(keybound((int)args[0].asInt(), (int)args[1].asInt()));
		});
		define("keyok", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 2) throw ArgumentError("keyok expects 2 arguments", l, c);
			return Value::Int(keyok((int)args[0].asInt(), args[1].asBool()));
		});
		define("nofilter", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 0) throw ArgumentError("nofilter expects 0 arguments", l, c);
			nofilter();
			return Value::None();
		});
		define("resize_term", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 2) throw ArgumentError("resize_term expects 2 arguments", l, c);
			return Value::Int(resize_term((int)args[0].asInt(), (int)args[1].asInt()));
		});
		define("resizeterm", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 2) throw ArgumentError("resizeterm expects 2 arguments", l, c);
			return Value::Int(resizeterm((int)args[0].asInt(), (int)args[1].asInt()));
		});
		define("set_escdelay", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 1) throw ArgumentError("set_escdelay expects 1 arguments", l, c);
			return Value::Int(set_escdelay((int)args[0].asInt()));
		});
		define("set_tabsize", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 1) throw ArgumentError("set_tabsize expects 1 arguments", l, c);
			return Value::Int(set_tabsize((int)args[0].asInt()));
		});
		define("use_default_colors", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 0) throw ArgumentError("use_default_colors expects 0 arguments", l, c);
			return Value::Int(use_default_colors());
		});
		define("use_legacy_coding", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 1) throw ArgumentError("use_legacy_coding expects 1 arguments", l, c);
			return Value::Int(use_legacy_coding((int)args[0].asInt()));
		});
		define("wresize", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 3) throw ArgumentError("wresize expects 3 arguments", l, c);
			return Value::Int(wresize((WINDOW *)(long long)args[0].asInt(), (int)args[1].asInt(), (int)args[2].asInt()));
		});
		define("use_extended_names", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 1) throw ArgumentError("use_extended_names expects 1 arguments", l, c);
			return Value::Int(use_extended_names(args[0].asBool()));
		});
		define("has_mouse", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 0) throw ArgumentError("has_mouse expects 0 arguments", l, c);
			return Value::Bool(has_mouse());
		});
		define("mouseinterval", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 1) throw ArgumentError("mouseinterval expects 1 arguments", l, c);
			return Value::Int(mouseinterval((int)args[0].asInt()));
		});
		define("mcprint", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 2) throw ArgumentError("mcprint expects 2 arguments", l, c);
			return Value::Int(mcprint((char *)args[0].asString().c_str(), (int)args[1].asInt()));
		});
		define("has_key", [=](const vector<Value> &args, int l, int c) {
			if (args.size() != 1) throw ArgumentError("has_key expects 1 arguments", l, c);
			return Value::Int(has_key((int)args[0].asInt()));
		});

		Value modVal;
		modVal.type = ValueType::CLASS;
		modVal.ref = moduleNamespace;
		env->set("Ncurses", modVal, false, false);
	}
