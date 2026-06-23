#pragma once
//written by 王麒超
#include <iostream>
#include <fstream>
#include <string>
#include"list_class.h"
using namespace std;

class word_manager {
private:
    ifstream is;
    ofstream os;
    word_list<strange_list, 0> lista;
    word_list<vague_list, 1> listb;
    word_list<familiar_list, 2> listc;
    string file;
    int random;

public:
    /*friend class LearnModule;*/
    word_manager(const string& filename)
        :file(filename),
        lista(), listb(), listc() {
        is.open(filename);
        if (!is.is_open()) {
            cerr << "错误：无法打开读取文件 " << filename << endl;
            exit(1); // 终止程序，避免后续卡死
        }
        is >> lista;
        is.clear();                // 清除eof/fail错误标记
        is.seekg(0, ios::beg);     // 读指针移到文件开头偏移0处
        is >> listb;
        is.clear();                // 清除eof/fail错误标记
        is.seekg(0, ios::beg);     // 读指针移到文件开头偏移0处
        is >> listc;
        is.close();
    }
    word_manager(const string& filename1, const string& filename2)
        :is(), file(filename2),
        lista(), listb(), listc() {
        is.open(filename1);
        if (!is.is_open()) {
            cerr << "错误：无法打开读取文件 " << filename1 << endl;
            exit(1); // 终止程序，避免后续卡死
        } 
        is >> lista;
        is.clear();                // 清除eof/fail错误标记
        is.seekg(0, ios::beg);     // 读指针移到文件开头偏移0处

        is >> listb;
        is.clear();                // 清除eof/fail错误标记
        is.seekg(0, ios::beg);     // 读指针移到文件开头偏移0处
        is >> listc;
        is.close();
    }
    ~word_manager() {

        os.open(file);
        if (!os.is_open()) {
             cerr << "错误：无法打开读取文件 " << file << endl;
             exit(1); // 终止程序，避免后续卡死
        }
       
        os << lista;
        os << listb;
        os << listc;
        os.close();
    
    }

    void word_change(int if_remember, int learn_type,int if_random) {
        switch (learn_type) {
        case 0: {
            Word* temp = lista.Delete();
            temp->change_state(memory(1));
            listb.add(temp);
            break;
        }
        case 1: {
            switch (if_remember) {
            case 0:
                // 什么都不做
                break;
            case 1: {
                // 将 listb 的头节点转移到 listc 尾部
                if (!if_random) {
                    Word* temp = listb.Delete();
                    temp->change_state((memory)2);
                    listc.add(temp);
                    break;
                }
                else
                {
                    Word* temp = listb.mid_cut(random);
                    temp->change_state((memory)2);
                    listc.add(temp);
                    break;
                }
            }
            default:
            {
                cout << "无效指令\n";
                break;
            }
            }
            break;
        }
        case 2: {
            switch (if_remember) {
            case 0:{
                break;
            }
            case 1: {
                Word* temp = listb.mid_cut(random);
                temp->change_state((memory)2);
                listc.add(temp);
                break;

            }

            }
        }
        default:
        {
            cout << "无效指令\n";
            break;
        }
        }
    }


    bool show(int new_or_old,int if_random)  {
        bool n;
        switch (new_or_old) {
        case 0:
        {
            n=lista.print_head();
            return n;
            break;
        }
        case 1:
        {
            if (!if_random) {
                n = listb.print_head();
                return n;
                break;
            }
            if(if_random==1)
            {
                n = random;
                cout << listb.mid_pick(random);
                return n;
                break;
            }
            else
            {
                cout << "show 参数错误\n";
                return 0;
                break;
            }
        }
        /*case 2:
        {
            n = listb.random_show();
            random = listb.random_show();
            return n;
            break;
        }*/
        default:
        {
            cout << "show 参数错误\n";
            return 0;
            break;
        }
        }


    }

    int locate_random(int if_random) {
        if (if_random) {
            random = listb.random_show();
            return random;
        }
        else
            return 0;
    }

    int spell(int if_random) {
        if (!listb.head_get())
        {
            cout << "无可复习单词！\n"; 
            return -1;
        }
        if (!if_random) {
            cout << "根据中文写英文：\n" << listb.head_get()->get_intep() << "：";

            string word_in;
            getline(cin, word_in);
            if (listb.head_get()->is_correct(word_in))
            {
                cout << " good!   \n\n";
                return 1;
            }
            else
            {
                cout << "It's wrong,let's review it!  \n\n";
                return 0;
            }
        }
        if(if_random==1)
        {
            cout << "根据中文写英文：\n" << listb.mid_pick(random)->get_intep() << "：";

            string word_in;
            getline(cin, word_in);
            if (listb.mid_pick(random)->is_correct(word_in))
            {
                cout << " good!   \n\n";
                return 1;
            }
            else
            {
                cout << "It's wrong,let's review it!  \n\n";
                return 0;
            }
        }
        else
        {
            cout << "无效参数。";
            return -1;
        }
    }//////////





};

