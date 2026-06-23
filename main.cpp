#include "Word.h"
#include "list_class.h"
#include "manager.h"

//written by 陆江天

int main() {
	string reserve_address;
	string book_address;
	int choose;
	cout << "请选择:\n接着上一次学习(输入0)\n导入新的单词书和保存地址(输入1)\n";
	cin >> choose;
	int temp = 0;
	int n = 0;
	int word_exist = 0;
	int if_spell = 0;//////////
	int if_random = -1;
	int location = 0;
	switch (choose) {
	case 0:
	{
		cout << "请输入保存地址\n";
		cin.get();
		getline(cin, reserve_address);
		word_manager manager(reserve_address);
		LearnModule interact;

		while (1) {
			temp = interact.start();
			if (temp == 2)
				break;
			if (temp == 1)//////////判断是否为复习
			{
				if_spell = interact.if_spell();
				if (if_spell) //判断是否选择拼写模式
				{
					if_random = interact.if_random();
					manager.locate_random(if_random);
					int i = manager.spell(if_random);
					if (i == 0)//若没拼对，则直接将单词转入待复习链表
					{
						n = 0;
						word_exist = manager.show(temp, if_random);
						manager.word_change(n, temp, if_random);
					}
					if (i == 1)//拼对则将单词转入熟悉链表。
					{
						n = 1;
						word_exist = manager.show(temp, if_random);
						manager.word_change(n, temp, if_random);
					}


				}
				else//不拼写则正常复习 
				{
					if_random = interact.if_random();
					manager.locate_random(if_random);
					word_exist = manager.show(temp, if_random);
					if (word_exist)
					{
						n = interact.if_remember();
						manager.word_change(n, temp, if_random);
					}


				}
			}//////////
			else
			{
				word_exist = manager.show(temp, 0);
				if (word_exist)
				{
					n = interact.if_remember();
					manager.word_change(n, temp,0);
				}
			}//学习新词直接看单词

		}
		return 0;
	}
	case 1:
	{
		cout << "请输入单词书地址\n";
		cin.get();
		getline(cin, book_address);
		cout << "请输入保存地址\n";
		getline(cin, reserve_address);
		word_manager manager(book_address, reserve_address);
		LearnModule interact;
		while (1) {
			temp = interact.start();
			if (temp == 2)
				break;
			if (temp == 1)//////////判断是否为复习
			{
				if_spell = interact.if_spell();
				if (if_spell) //判断是否选择拼写模式
				{
					if_random = interact.if_random();
					manager.locate_random(if_random);
					int i = manager.spell(if_random);
					if (i == 0)//若没拼对，则直接将单词转入待复习链表
					{
						n = 0;
						word_exist = manager.show(temp, if_random);
						manager.word_change(n, temp, if_random);
					}
					if (i == 1)//拼对则将单词转入熟悉链表。
					{
						n = 1;
						word_exist = manager.show(temp, if_random);
						manager.word_change(n, temp, if_random);
					}


				}
				else//不拼写则正常复习 
				{
					if_random = interact.if_random();
					manager.locate_random(if_random);
					word_exist = manager.show(temp, if_random);
					if (word_exist)
					{
						n = interact.if_remember();
						manager.word_change(n, temp, if_random);
					}


				}
			}//////////
			else
			{
				word_exist = manager.show(temp, 0);
				if (word_exist)
				{
					n = interact.if_remember();
					manager.word_change(n, temp, 0);
				}
			}//学习新词直接看单词

		}
		return 0;
		
	}


	}
}