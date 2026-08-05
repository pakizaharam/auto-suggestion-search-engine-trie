#include<iostream>
#include<fstream>
#include<vector>
#include<cstdlib>
using namespace std;

void saveHistoryToFile(vector<string> &history);

class Node
{
	public:
		bool end;
		Node *child[26];
		Node()
		{
			end=false;
			for(int i=0;i<26;i++)
			{
				child[i]=NULL;
			}
		}
};

class Trie
{
	public:
		Node *root;
		vector<string> history;

		Trie()
		{
			root=new Node();
		}

		void insert(string word)
		{
			Node *curr=root;
			for(int i=0;i<(int)word.length();i++)
			{
				int index=word[i]-'a';
				if(curr->child[index]==NULL)
				{
					curr->child[index]=new Node();
				}
				curr=curr->child[index];
			}
			curr->end=true;
		}

		void collect(Node *root,string word,vector<string> &result)
		{
			if(root==NULL)
			{
				return;
			}
			if(root->end)
			{
				result.push_back(word);
			}
			for(int i=0;i<26;i++)
			{
				if(root->child[i]!=NULL)
				{
					collect(root->child[i],word+char('a'+i),result);
				}
			}
		}

		vector<string> suggest(string prefix)
		{
			vector<string> result;
			Node *curr=root;
			for(int i=0;i<(int)prefix.length();i++)
			{
				int idx=prefix[i]-'a';
				if(curr->child[idx]==NULL)
				{
					return result;
				}
				curr=curr->child[idx];
			}
			collect(curr,prefix,result);
			return result;
		}

		vector<string> showAll()
		{
			vector<string> result;
			collect(root,"",result);
			return result;
		}

		void addHistory(string word)
		{
			for(int i=0;i<(int)history.size();i++)
			{
				if(history[i]==word)
				{
					history.erase(history.begin()+i);
					break;
				}
			}

			history.insert(history.begin(),word);
			if(history.size()>5)
			{
				history.erase(history.begin()+5);
			}

			saveHistoryToFile(history);
		}
};

string toLowerCase(string s)
{
	for(int i=0;i<(int)s.length();i++)
	{
		s[i]=tolower(s[i]);
	}
	return s;
}

void clearScreen()
{
	system("cls");
}

void waitForEnter()
{
	cout<<endl<<"Press Enter to go back to menu...";
	cin.ignore();
	cin.get();
}

void saveWordToFile(string word)
{
	ofstream file("words.txt", ios::app);
	file<<word<<endl;
	file.close();
}

void saveHistoryToFile(vector<string> &history)
{
	ofstream file("history.txt");

	for(int i=0;i<(int)history.size();i++)
	{
		file<<history[i]<<endl;
	}

	file.close();
}

void loadWordsFromFile(Trie &t1)
{
	ifstream file("words.txt");
	string word;
	while(file>>word)
	{
		t1.insert(word);
	}
	file.close();
}

void loadHistoryFromFile(Trie &t1)
{
	ifstream file("history.txt");
	string word;
	while(file>>word)
	{
		t1.history.push_back(word);
	}
	file.close();
}
void printMenu()
{
	clearScreen();
	cout<<endl;
	cout<<"===================================="<<endl;
	cout<<"  AUTO-SUGGESTION SEARCH ENGINE"<<endl;
	cout<<"===================================="<<endl;
	cout<<"1. Insert New Word"<<endl;
	cout<<"2. Search Prefix"<<endl;
	cout<<"3. Show Suggestions"<<endl;
	cout<<"4. Show Search History"<<endl;
	cout<<"5. Exit"<<endl;
	cout<<"Enter your choice: ";
}

int main()
{
	system("color F0");

	Trie t1;
	t1.insert("apple");
t1.insert("app");
t1.insert("application");
t1.insert("apply");
t1.insert("ant");

t1.insert("ball");
t1.insert("bat");
t1.insert("balloon");
t1.insert("banana");
t1.insert("battle");

t1.insert("car");
t1.insert("card");
t1.insert("care");
t1.insert("cat");
t1.insert("cater");

t1.insert("dog");
t1.insert("door");
t1.insert("doll");
t1.insert("dot");
t1.insert("dragon");

t1.insert("eat");
t1.insert("eagle");
t1.insert("earth");
t1.insert("edge");
t1.insert("engine");

t1.insert("fan");
t1.insert("fast");
t1.insert("farm");
t1.insert("father");
t1.insert("fun");

t1.insert("game");
t1.insert("garden");
t1.insert("gap");
t1.insert("gate");
t1.insert("goat");

t1.insert("hat");
t1.insert("hand");
t1.insert("happy");
t1.insert("harbor");
t1.insert("hill");

t1.insert("ice");
t1.insert("idea");
t1.insert("image");
t1.insert("iron");
t1.insert("island");

t1.insert("jam");
t1.insert("jacket");
t1.insert("jar");
t1.insert("jump");
t1.insert("jungle");

t1.insert("kite");
t1.insert("king");
t1.insert("key");
t1.insert("kind");
t1.insert("kitchen");

t1.insert("lamp");
t1.insert("land");
t1.insert("lion");
t1.insert("leaf");
t1.insert("light");

t1.insert("man");
t1.insert("map");
t1.insert("moon");
t1.insert("mouse");
t1.insert("market");

t1.insert("name");
t1.insert("night");
t1.insert("note");
t1.insert("nest");
t1.insert("net");

t1.insert("orange");
t1.insert("oil");
t1.insert("open");
t1.insert("order");
t1.insert("oxygen");

t1.insert("pen");
t1.insert("paper");
t1.insert("park");
t1.insert("party");
t1.insert("plane");

t1.insert("queen");
t1.insert("quick");
t1.insert("quiz");
t1.insert("quiet");
t1.insert("query");

t1.insert("rat");
t1.insert("rain");
t1.insert("road");
t1.insert("river");
t1.insert("robot");

t1.insert("sun");
t1.insert("sand");
t1.insert("star");
t1.insert("school");
t1.insert("sky");

t1.insert("tree");
t1.insert("train");
t1.insert("trap");
t1.insert("table");
t1.insert("time");

t1.insert("umbrella");
t1.insert("unicorn");
t1.insert("unit");
t1.insert("use");
t1.insert("user");

t1.insert("van");
t1.insert("value");
t1.insert("vector");
t1.insert("victory");
t1.insert("voice");

t1.insert("water");
t1.insert("wall");
t1.insert("window");
t1.insert("wind");
t1.insert("wolf");

t1.insert("xray");
t1.insert("xenon");
t1.insert("xylophone");

t1.insert("yak");
t1.insert("yellow");
t1.insert("youth");
t1.insert("yard");

t1.insert("zebra");
t1.insert("zero");
t1.insert("zinc");
t1.insert("zone");
t1.insert("zoom");

	loadWordsFromFile(t1);
	loadHistoryFromFile(t1);

	int choice;
	bool running=true;

	while(running)
	{
		printMenu();
		cin>>choice;

		if(choice==1)
		{
			clearScreen();
			cout<<"===== INSERT NEW WORD ====="<<endl;
			cout<<"Enter word: ";
			string word;
			cin>>word;
			word=toLowerCase(word);
			t1.insert(word);
			saveWordToFile(word);
			cout<<"\""<<word<<"\" inserted successfully!"<<endl;
			waitForEnter();
		}
		else if(choice==2)
		{
			clearScreen();
			cout<<"===== SEARCH PREFIX ====="<<endl;
			cout<<"Search: ";
			string prefix;
			cin>>prefix;
			prefix=toLowerCase(prefix);

			vector<string> result=t1.suggest(prefix);

			if(result.empty())
			{
				cout<<"No suggestions found."<<endl;
			}
			else
			{
				cout<<"Suggestions:"<<endl;
				for(int i=0;i<(int)result.size();i++)
				{
					cout<<"  "<<(i+1)<<". "<<result[i]<<endl;
				}
				cout<<"Select suggestion number (0 to skip): ";
				int sel;
				cin>>sel;
				if(sel>=1 && sel<=(int)result.size())
				{
					string selected=result[sel-1];
					t1.addHistory(selected);
					cout<<"Selected Word: "<<selected<<endl;
				}
			}
			waitForEnter();
		}
		else if(choice==3)
		{
			clearScreen();
			cout<<"===== SHOW SUGGESTIONS (ALL WORDS) ====="<<endl;
			vector<string> result=t1.showAll();
			for(int i=0;i<(int)result.size();i++)
			{
				cout<<"  "<<(i+1)<<". "<<result[i]<<endl;
			}
			waitForEnter();
		}
		else if(choice==4)
		{
			clearScreen();
			cout<<"===== SEARCH HISTORY (LAST 5) ====="<<endl;

			if(t1.history.empty())
			{
				cout<<"No history yet."<<endl;
			}
			else
			{
				for(int i=0;i<(int)t1.history.size();i++)
				{
					cout<<"  "<<(i+1)<<". "<<t1.history[i]<<endl;
				}
			}

			waitForEnter();
		}
		else if(choice==5)
		{
			running=false;
		}
		else
		{
			clearScreen();
			cout<<"Invalid choice."<<endl;
			waitForEnter();
		}
	}

	clearScreen();
	cout<<"Exiting Auto-Suggestion Engine. Goodbye!"<<endl;
	return 0;
}
