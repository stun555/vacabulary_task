#pragma once
//written by 陆江天
#include<iostream>

template<class T,int list_type>
class word_list
{
private:

    Word* info = nullptr;
    word_list<T,list_type>* link = nullptr;
    
public:

    // 结点构造
    word_list(Word* p)
    {
        if (p) {
            info = p;
            link = nullptr;
        }
    }
    word_list()
    {
        Word* pw = new Word();
        info = pw;
        link = nullptr;
    }

    word_list(const word_list& w) {
        info = new Word(*w.info);
        word_list* p = w.link;
        while (p) {
            Word t = *p->info;
            Word* new_info = new Word(t);
            add(new_info);
            p = p->link;
        }
    }

    bool print_head()const {
        if (!link)
        {
            cout << "单词表无单词。";
            return 0;
        }
        link->info->get_info();
        return 1;
    }

    // 尾部添加结点
     void add(Word* pData)
    {
         if (!pData)
             return;
        word_list* cur = this;
        while (cur->link != nullptr)
            cur = cur->link;
        cur->link = new word_list(pData);
        return;
    }

    // 头部删除（删表头后第一个有效结点）
    Word* Delete()
    {
        if (link == nullptr)
            return nullptr;             //       ??????????????????????????   attention
        word_list* del = link;
        link = del->link;
        del->link = nullptr;
        Word* temp = del->info;
        //delete del->info;
        return temp;
    }

    friend ofstream& operator<<(ofstream& os, word_list<T, list_type>& list) {
        word_list* p = list.link;
        while (p != nullptr) {
            os << p->info;
            p = p->link;
        }
        return os;
    }

    friend ifstream& operator>>(ifstream& is, word_list<T,list_type>& list) {
        word_list* pw=new word_list();
        word_list* p = &list;
        //is >> pw->info;
        while (is>>pw->info) {
            if (pw->info->get_state() != (memory)list_type) {
                continue;
            }
            p->link = pw;
            p = p->link;
            pw = new word_list();
            //get_info = true;
            //is >>pw->info;
        }
        /*if (!get_info) {
            list.link = nullptr;
        }*/
        return is;
    }

    int random_show() {
       int n = 0;
           word_list * p;
       for (p = this; p->link; p = p->link) {
           n++;
       }
       if (!n)
           return 0;
       srand(time(0));
       int rdm = (rand() % n) + 1;
       /*int i;
       p = this;
       for (i = 1; i <= rdm; i++) {
           p = p->link;
       }

       p->info->get_info();*/
       return rdm;
   }
   
   Word* mid_cut(int place) {
       if (!place) {
           cout<<"mid_cut出错\n";
           return nullptr;
       }
       int i;
       word_list* p = this;
       word_list* pw;
       for (i = 1; i < place; i++) {
           p = p->link;
       }
       pw = p->link;
       p->link = p->link->link;
       pw->link = nullptr;
       return pw->info;
   }


   Word* mid_pick(int place) {
       if (!place) {
           cout << "mid_pick出错\n";
           return nullptr;
       }
       int i;
       word_list* p = this;
       for (i = 1; i <= place; i++) {
           p = p->link;
       }
       return p->info;
   }




    // 析构释放全部结点
    ~word_list()
    {
        delete link;
    }

    Word* head_get() {
        if (!link) return nullptr;
        return link->info;
    }/////////

};


class strange_list {

};

class vague_list  {

};
class familiar_list {

};
//创建对象示例：word_list<strange_list> s;