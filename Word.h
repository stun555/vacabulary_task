#pragma once

//written by 李镕天
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <algorithm>
enum memory { strange = 0, vague = 1, familiar = 2 };
using namespace std;
class Word {
private:
	string word;
	string intep;
	memory state;

public:
	Word(string w=" ", string in = " ", memory s = memory(0)) {
		word = w;
		intep = in;
		state = s;
	}
	Word(const Word& w) {
		word = w.word;
		intep = w.intep;
		state = w.state;
	}
	void get_info() {
		cout << "【单词】" << word << endl;
		cout << "【释义】" << intep << endl;
	}
	memory get_state() {
		/*string tag[] = { "新词", "模糊待复习", "熟练掌握" };

		cout << "【记忆等级】" << tag[state] << "\n";*/
		return state;
	}
	void change_state(memory s) {
		state = s;
	}
	friend ofstream& operator<<(ofstream& os, Word* w) {
		os << w->state << '\n' <<
			w->word << '\n' << w->intep << '\n';
		return os;
	}
	friend ostream& operator<<(ostream& os, Word* w) {
		os << w->state << '\n' <<
			w->word << '\n' << w->intep << '\n';
		return os;
	}
	friend ifstream& operator>>(ifstream& is, Word* w) {
		int n;
		if (is >> n) {
			is.get();
			getline(is, w->word);
			getline(is, w->intep);
			w->state = memory(n);
		}
		
		return is;
	}
	friend istream& operator>>(istream& is, Word* w) {
		int n;
		if (is >> n) {
			is.get();
			getline(is, w->word);
			getline(is, w->intep);
			w->state = memory(n);
		}

		return is;
	}

	bool is_correct(string word_in) {
		return word == word_in;
	}///////////////

	string get_intep() {
		return intep;
	}/////////////

};
class LearnModule {
	
public:
	int start() {
		cout << "\n========== 智能背单词系统 ==========\n";
		cout << "0. 新背单词\n";
		cout << "1. 复习单词\n";
		cout << "2. 退出程序\n";
		cout << "====================================\n";
		cout << "请输入功能编号：";

		int k;
		cin >> k;
		cin.get();///////////////
		return k;
	}

	int if_remember() {

		cout << "请输入功能编号：\n";
		cout << "不记得请输入0，记得输入1\n";
		int k;
		cin >> k;
		cin.get();/////////////////////////
		return k;
	}

	int if_spell() {
		cout << "请选择复习模式：\n拼写（1）   背诵（0）\n";
		int n;
		cin >> n;
		cin.get();////////////
		return n;
	}/////////
	
	int if_random() {
		cout << "请选择复习模式：\n随机复习（1）   从头复习（0）\n";
		int n;
		cin >> n;
		while (n != 0 && n != 1) {
			cin.clear();
			cin >> n;
		}

		cin.get();////////////
		return n;
	}
};

