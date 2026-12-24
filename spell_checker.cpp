#include<iostream>
#include<conio.h>
#include<string>
#include<fstream>
using namespace std;
class Node
{
public:
    bool endWord;
    Node*child[26];
    Node()
    {
        endWord=false;
        for(int i=0;i<26;i++)
        {
            child[i]=NULL;
        }
    }
};
class SpellChecker
{
private:
    Node*root;
    string history[100];
    int historyCount=0;
public:
    SpellChecker()
    {
        root=new Node();
    }
    string toLower(string word)
    {
        for(int i=0;i<word.length();i++)
        {
            if(word[i]>='A' && word[i]<='Z')
            {
                word[i]=word[i]+32;
            }
        }
        return word;
    }
    void addHistory(string word)
    {
    	if(historyCount<100)
    	{
            history[historyCount]=word;
            historyCount++;
        }
    }
    void showHistory()
    {
        cout<<"\nSearch History: "<<endl;
        if(historyCount==0)
        {
            cout<<"No History Found"<<endl;
            return;
        }
        for(int i=0;i<historyCount;i++)
        {
            cout<<i+1<<". "<<history[i]<<endl;
        }
    }
    void insert(string word)
    {
        word=toLower(word);
        Node*current=root;
        for(int i=0;i<word.length();i++)
        {
            int index=word[i]-'a';
            if(index<0 || index>25)
            {
                return;
            }
            if(current->child[index]==NULL)
            {
                current->child[index]=new Node();
            }
            current=current->child[index];
        }
        current->endWord=true;
    }
    bool search(string word)
    {
        word=toLower(word);
        addHistory(word);
        Node*current=root;
        for(int i=0;i<word.length();i++)
        {
            int index=word[i]-'a';
            if(index<0 || index>25)
            {
                return false;
            }
            if(current->child[index]==NULL)
            {
                return false;
            }
            current=current->child[index];
        }
        return current->endWord;
    }
    void display(Node*current,string word)
    {
        if(current->endWord==true)
        {
            cout<<word<<endl;
        }
        for(int i=0;i<26;i++)
        {
            if(current->child[i]!=NULL)
            {
                char ch=i+'a';
                display(current->child[i],word+ch);
            }
        }
    }
    void suggestions(string prefix)
    {
        prefix=toLower(prefix);
        Node*current=root;
        for(int i=0;i<prefix.length();i++)
        {
            int index=prefix[i]-'a';
            if(index<0 || index>25)
            {
                cout<<"Invalid Input"<<endl;
                return;
            }
            if(current->child[index]==NULL)
            {
                cout<<"No Suggestions Found"<<endl;
                return;
            }
            current=current->child[index];
        }
        cout<<"\nSuggestions:\n"<<endl;
        display(current,prefix);
    }
    void autoCorrect(string word)
    {
        word=toLower(word);
        cout<<"\nDid You Mean:\n"<<endl;
        if(word.length()>=2)
        {
            suggestions(word.substr(0,2));
        }
        else
        {
            suggestions(word.substr(0,1));
		}
    }
    int countWords(Node* current)
    {
        if(current==NULL)
        {
            return 0;
        }
        int count=0;
        if(current->endWord==true)
        {
            count++;
        }
        for(int i=0;i<26;i++)
        {
            count+=countWords(current->child[i]);
        }
        return count;
    }
    void totalWords()
    {
        cout<<"\nTotal Words In Dictionary: "<<countWords(root)<<endl;
    }
    void displayAllWords()
    {
        cout<<"\nDictionary Words:\n"<<endl;
        display(root,"");
    }
    bool deleteWord(Node* current,string word,int depth)
    {
        if(current==NULL)
        {
            return false;
        }
        if(depth==word.length())
        {
            if(current->endWord)
            {
                current->endWord=false;
                return true;
            }
            return false;
        }
        int index=word[depth]-'a';
        return deleteWord(current->child[index],word,depth+1);
    }
    void removeWord(string word)
    {
        word=toLower(word);
        if(deleteWord(root,word,0))
        {
            cout<<"Word Deleted Successfully"<<endl;
        }
        else
        {
            cout<<"Word Not Found"<<endl;
        }
    }
    void checkSentence(string sentence)
    {
        string word="";
        cout<<"\nSentence Checking Result:\n"<<endl;
        for(int i=0;i<=sentence.length();i++)
        {
            if(sentence[i]==' ' || sentence[i]=='\0')
            {
                if(word!="")
                {
                	string lowerWord=toLower(word);
                    if(search(lowerWord))
                    {
                        cout<<word<<" = Correct"<<endl;
                    }
                    else
                    {
                        cout<<word<<" = Incorrect"<<endl;
                        autoCorrect(lowerWord);
                    }
                }
                word="";
            }
            else
            {
                word=word+sentence[i];
            }
        }
    }
    void loadDictionary()
    {
        ifstream file("dictionary.txt");
        if(!file)
        {
        	cout<<"Dictionary not found!"<<endl;
        	return;
		}
        string word;
        while(file>>word)
        {
            insert(word);
        }
        file.close();
    }
};
int main()
{
    SpellChecker s;
    s.loadDictionary();
    int choice;
    string word;
    string sentence;
    do
    {
        cout<<"\n\tSPELL CHECKER SYSTEM"<<endl;
        cout<<"\n1. Insert Word"<<endl;
        cout<<"2. Search Word"<<endl;
        cout<<"3. Word Suggestions"<<endl;
        cout<<"4. Count Total Words"<<endl;
        cout<<"5. Display Dictionary"<<endl;
        cout<<"6. Check Sentence"<<endl;
        cout<<"7. Delete Word"<<endl;
        cout<<"8. Search History"<<endl;
        cout<<"9. Exit"<<endl<<endl;
        cout<<"Enter Choice: ";
        cin>>choice;
        cin.ignore();
        if(choice==1)
        {
        	system("cls");
        	cout<<"\tInsert Word"<<endl;
            cout<<"Enter Word: ";
            cin>>word;
            s.insert(word);
            cout<<"Word Inserted Successfully"<<endl;
        }
        else if(choice==2)
        {
        	system("cls");
        	cout<<"\tSearch Word"<<endl;
            cout<<"Enter Word: ";
            cin>>word;
            if(s.search(word))
            {
                cout<<"Correct Spelling"<<endl;
            }
            else
            {
                cout<<"Incorrect Spelling"<<endl;
                s.autoCorrect(word);
            }
        }
        else if(choice==3)
        {
        	system("cls");
        	cout<<"\tWord Suggestions"<<endl;
            cout<<"Enter Prefix: ";
            cin>>word;
            s.suggestions(word);
        }
        else if(choice==4)
        {
        	system("cls");
        	cout<<"\tCount Total Words"<<endl;
            s.totalWords();
        }
        else if(choice==5)
        {
        	system("cls");
        	cout<<"\tDisplay Dictionary"<<endl;
            s.displayAllWords();
        }
        else if(choice==6)
        {
        	system("cls");
        	cout<<"\tCheck Sentence"<<endl;
            cout<<"Enter Sentence: ";
            getline(cin,sentence);
            s.checkSentence(sentence);
        }
        else if(choice==7)
        {
        	system("cls");
        	cout<<"\tDelete Word"<<endl;
            cout<<"Enter Word To Delete: ";
            cin>>word;
            s.removeWord(word);
        }
        else if(choice==8)
        {
        	system("cls");
        	cout<<"\tSearch History"<<endl;
            s.showHistory();
        }
        else if(choice==9)
        {
        	system("cls");
        	cout<<"\tExit"<<endl;
            cout<<"Program Ended"<<endl;
        }
        else
        {
        	system("cls");
            cout<<"Invalid Choice"<<endl;
        }
    }
    while(choice!=9);
    return 0;
}
