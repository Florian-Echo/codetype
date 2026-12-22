// CodeType: standalone C++17 typing trainer (Android/Cxxdroid, Linux, Windows).
// Compile: g++ -std=c++17 -O2 codetype.cpp -o codetype
#include <algorithm>
#include <chrono>
#include <cctype>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <iterator>
#include <map>
#include <random>
#include <sstream>
#include <string>
#include <vector>

#ifdef _WIN32
#include <conio.h>
#include <io.h>
#include <windows.h>
#else
#include <termios.h>
#include <unistd.h>
#include <sys/ioctl.h>
#endif

using namespace std;
using Clock = chrono::steady_clock;
struct Exercise { string title, text; bool words; };
const vector<Exercise> exercises = {
    {"Operators and symbols", R"CT({} [] () <> ; : , . # & * + - / % = ! | ^ ~ ?
== != <= >= && || ++ -- += -= << >>)CT", false},
    {"Variables and I/O", R"CT(int n;
cin >> n;
long long ans = 0;
double pi = 3.14159;
cout << ans << '\n';)CT", false},
    {"Conditions and loops", R"CT(for (int i = 0; i < n; ++i) {
    if (a[i] % 2 == 0) {
        cout << a[i] << ' ';
    }
}
while (n > 0) {
    n /= 2;
})CT", false},
    {"Functions", R"CT(int gcd(int a, int b) {
    return b == 0 ? a : gcd(b, a % b);
}

bool is_even(int x) {
    return x % 2 == 0;
})CT", false},
    {"vector", R"CT(vector<int> a(n);
for (auto &x : a) {
    cin >> x;
}
sort(a.begin(), a.end());
a.erase(unique(a.begin(), a.end()), a.end());
for (int x : a) cout << x << ' ';)CT", false},
    {"unordered_map", R"CT(unordered_map<int, int> cnt;
for (int x : a) {
    ++cnt[x];
}
for (const auto &[key, value] : cnt) {
    cout << key << ": " << value << '\n';
})CT", false},
    {"queue and stack", R"CT(queue<int> q;
stack<int> s;
q.push(1);
s.push(2);
while (!q.empty()) {
    int u = q.front();
    q.pop();
    s.push(u);
}
while (!s.empty()) {
    cout << s.top() << ' ';
    s.pop();
})CT", false},
    {"Binary search", R"CT(int l = 0, r = n - 1;
while (l <= r) {
    int mid = l + (r - l) / 2;
    if (a[mid] == target) return mid;
    if (a[mid] < target) l = mid + 1;
    else r = mid - 1;
}
return -1;)CT", false},
    {"Dynamic programming", R"CT(vector<int> dp(n, 1);
int ans = 0;
for (int i = 0; i < n; ++i) {
    for (int j = 0; j < i; ++j) {
        if (a[j] < a[i]) {
            dp[i] = max(dp[i], dp[j] + 1);
        }
    }
    ans = max(ans, dp[i]);
})CT", false},
    {"Segment tree", R"CT(long long query(int p, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) return tree[p];
    int mid = (l + r) / 2;
    long long ans = 0;
    if (ql <= mid) ans += query(p * 2, l, mid, ql, qr);
    if (qr > mid) ans += query(p * 2 + 1, mid + 1, r, ql, qr);
    return ans;
})CT", false},
    {"Hello, C++!", R"CT(#include <iostream>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << "Hello, C++!" << '\n';
    return 0;
})CT", false},
    {"Prefix sums", R"CT(#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, q;
    cin >> n >> q;
    vector<long long> sum(n + 1);
    for (int i = 1; i <= n; ++i) {
        int x;
        cin >> x;
        sum[i] = sum[i - 1] + x;
    }
    while (q--) {
        int l, r;
        cin >> l >> r;
        cout << sum[r] - sum[l - 1] << '\n';
    }
    return 0;
})CT", false},
};
const string commonWords =
    "the and for with you that this from have not are but "
    "all can one out use how now new get see good time "
    "day work make want take look find come know give need help "
    "keep think say tell read write name book home school room water "
    "light night right left small large long short open close first last "
    "next point line word page place world life people hand head heart "
    "mind play move game talk walk run jump start stop stay turn "
    "call learn study try show change grow live love nice happy friend "
    "family today tomorrow morning evening always often never every some many most "
    "more less only very also after before again under over between about "
    "other another each both such same here there where when while which "
    "why who what would could should into upon down away back near "
    "far high low fast slow easy hard clear black white green blue "
    "red brown yellow quiet sound music plant tree river sky cloud rain "
    "snow sun moon star earth fire wind beach travel city country road "
    "train house table chair paper pencil answer question number letter language story "
    "example simple "
    ;
const string longWords =
    "beautiful wonderful important different interesting comfortable intelligent independent knowledge experience information education "
    "science technology universe discovery adventure imagination remember understand attention direction question answer "
    "confidence development communication opportunity environment responsibility friendship happiness impossible possible necessary favorite "
    "language practice exercise sentence paragraph keyboard character beginner advanced accurate accuracy efficient "
    "progress success challenge creative solution problem algorithm computer programming memory function structure "
    "variable condition iteration recursion sequence array template object integer standard compiler expression "
    "exception library collection element index operator priority performance randomization asynchronous inheritance implementation "
    "application interface documentation synchronization "
    ;

const string historyPath = "codetype_history.txt";
const size_t maxExercise = 30000;
struct Stats {
    size_t attempts = 0, hits = 0, typed = 0, position = 0;
    map<char, size_t> mistakes;
    Clock::time_point start;
    bool started = false;
    void begin() { if (!started) { start = Clock::now(); started = true; } }
    double seconds() const {
        return started ? chrono::duration<double>(Clock::now() - start).count() : 0.0;
    }
    double cpm() const { return typed * 60.0 / max(1.0, seconds()); }
    double accuracy() const { return attempts ? 100.0 * hits / attempts : 100.0; }
};

string label(char c) {
    if (c == ' ') return "Space";
    if (c == '\n') return "Enter";
    if (c == '\t') return "Tab";
    return string(1,c);
}

class Terminal {
#ifdef _WIN32
    DWORD previous = 0;
    HANDLE output = INVALID_HANDLE_VALUE;
#else
    termios previous{};
#endif
    bool enabled = false;
public:
    Terminal(bool request) {
        if (!request) return;
#ifdef _WIN32
        if (!_isatty(_fileno(stdin)) || !_isatty(_fileno(stdout))) return;
        output = GetStdHandle(STD_OUTPUT_HANDLE);
        if (output == INVALID_HANDLE_VALUE || !GetConsoleMode(output,&previous)) return;
        if (!SetConsoleMode(output, previous | ENABLE_VIRTUAL_TERMINAL_PROCESSING)) return;
        enabled = true;
#else
        if (!isatty(STDIN_FILENO) || !isatty(STDOUT_FILENO)) return;
        if (tcgetattr(STDIN_FILENO,&previous) != 0) return;
        termios t = previous;
        t.c_lflag &= ~(ICANON | ECHO | ISIG | IEXTEN);
        t.c_iflag &= ~(IXON | ICRNL | INLCR | IGNCR);
        t.c_cc[VMIN] = 1; t.c_cc[VTIME] = 0;
        enabled = tcsetattr(STDIN_FILENO,TCSANOW,&t) == 0;
#endif
    }
    ~Terminal() {
        if (!enabled) return;
#ifdef _WIN32
        SetConsoleMode(output,previous);
#else
        tcsetattr(STDIN_FILENO,TCSANOW,&previous);
#endif
        cout << "\033[0m" << flush;
    }
    bool active() const { return enabled; }
    int key() {
#ifdef _WIN32
        int c = _getch();
        if (c == 0 || c == 224) { _getch(); return -2; }
        return c;
#else
        return cin.get();
#endif
    }
};

int columns() {
#ifdef _WIN32
    CONSOLE_SCREEN_BUFFER_INFO i{};
    if (GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE),&i))
        return max(12,int(i.srWindow.Right-i.srWindow.Left+1));
#else
    winsize w{};
    if (ioctl(STDOUT_FILENO,TIOCGWINSZ,&w)==0 && w.ws_col)
        return max(12,int(w.ws_col));
#endif
    return 72;
}
string readLine(const string& prompt) {
    cout << prompt << flush;
    string s;
    if (!getline(cin,s)) return "";
    if (!s.empty() && s.back()=='\r') s.pop_back();
    return s;
}
int menu(const string& prompt, int low, int high) {
    while (cin) {
        string line=readLine(prompt);
        if (!cin) return low;
        istringstream in(line);
        int x; char extra;
        if ((in>>x) && !(in>>extra) && x>=low && x<=high) return x;
        cout << "Enter " << low << "-" << high << ".\n";
    }
    return low;
}
vector<string> splitWords(const string& pool) {
    istringstream in(pool);
    return {istream_iterator<string>(in),istream_iterator<string>()};
}
Exercise randomWords(int level,int count) {
    vector<string> words = splitWords(level==2 ? longWords : commonWords);
    if (level==3) {
        auto extra=splitWords(longWords);
        words.insert(words.end(),extra.begin(),extra.end());
    }
    sort(words.begin(),words.end());
    words.erase(unique(words.begin(),words.end()),words.end());
    static mt19937 rng(random_device{}());
    shuffle(words.begin(),words.end(),rng);
    string text;
    for (int i=0;i<count && size_t(i)<words.size();++i) {
        if (i) text+=' ';
        text+=words[i];
    }
    return {string("Words - ")+(level==1?"common":level==2?"advanced":"mixed"),text,true};
}
void printTarget(const Exercise& ex) {
    cout << "\n=== " << ex.title << " ===\n";
    if (!ex.words) cout << ex.text << '\n';
    else {
        int width=max(20,columns()-2), used=0;
        istringstream in(ex.text); string word;
        while (in>>word) {
            if (used && used+1+int(word.size())>width) {cout<<'\n';used=0;}
            if (used) {cout<<' ';++used;}
            cout<<word; used+=int(word.size());
        }
        cout<<'\n';
    }
    cout << "\n" << ex.text.size() << " characters\n";
}
void showLive(const Exercise& ex,const Stats& s,bool error) {
    // Limit the live preview to one physical terminal row.
    int width=columns();
    size_t n=ex.text.size(), pos=s.position;
    size_t room=size_t(max(1,width-6)), start=pos>room/2?pos-room/2:0;
    size_t stop=min(n,start+room);
    cout << "\r\033[2K";
    if (start) cout << "...";
    for (size_t i=start;i<stop;++i) {
        char c=ex.text[i]=='\n'?'|':ex.text[i];
        if (i==pos) cout << (error?"\033[41;97m":"\033[47;30m") << (c==' '?'_':c) << "\033[0m";
        else if (i<pos) cout << "\033[32m" << c << "\033[0m";
        else cout << c;
    }
    if (stop<n) cout << "...";
    cout << "\033[0m\n\033[2K";
    ostringstream info;
    info << pos << "/" << n << " " << int(s.accuracy()+0.5) << "% "
         << int(s.cpm()+0.5) << "CPM";
    if (pos<n) info << (error?" Wrong: ":" Next: ") << label(ex.text[pos]);
    string msg=info.str();
    if (msg.size()>=size_t(width)) msg.resize(size_t(width-1));
    cout << msg << "\033[1A\r" << flush;
}
bool runRaw(const Exercise& ex,Stats& s,Terminal& t,bool autoIndent) {
    cout << "Type the target. | = Enter; Esc/Ctrl+C = cancel.\n";
    if (!ex.words) cout << "Tab fills leading spaces; auto-indent is " << (autoIndent?"ON":"OFF") << ".\n";
    vector<bool> counted(ex.text.size(),false);
    bool error=false;
    showLive(ex,s,false);
    while (s.position<ex.text.size()) {
        int k=t.key();
        if (k==-2) continue;
        if (k==EOF || k==27 || k==3 || k==4) {cout<<"\033[1B\r\033[2K\nCancelled.\n";return false;}
        if (k==8 || k==127) {
            if (error) error=false;
            else if (s.position) {
                --s.position;
                if (counted[s.position]) {--s.typed;counted[s.position]=false;}
            }
            showLive(ex,s,false); continue;
        }
        if (k=='\r') k='\n';
        if (k<0 || k>126 || (k<32 && k!='\n' && k!='\t')) continue;
        s.begin();
        size_t fill=0;
        if (k=='\t' && !ex.words) {
            while (fill<4 && s.position+fill<ex.text.size() && ex.text[s.position+fill]==' ') ++fill;
        }
        if (fill) {
            for (size_t i=0;i<fill;++i) {++s.attempts;++s.hits;++s.typed;counted[s.position++]=true;}
            error=false;
        } else {
            ++s.attempts;
            char expected=ex.text[s.position];
            if (char(k)==expected) {
                ++s.hits; ++s.typed; counted[s.position++]=true; error=false;
                if (k=='\n' && autoIndent && !ex.words)
                    while (s.position<ex.text.size() && ex.text[s.position]==' ') ++s.position;
            } else { ++s.mistakes[expected]; error=true; }
        }
        showLive(ex,s,error);
    }
    cout << "\033[1B\r\033[2K\n";
    return true;
}

// Fallback for IDE consoles where stdin is not an interactive TTY.
bool runLines(const Exercise& ex,Stats& s,bool autoIndent) {
    cout << "Line mode: type each displayed line and press Enter.\n"
         << "Type :quit on a line to cancel.\n";
    size_t pos=0;
    while (pos<ex.text.size()) {
        size_t end=ex.text.find('\n',pos);
        if (end==string::npos) end=ex.text.size();
        // Divide a long word exercise into small groups; spaces between groups are automatic.
        if (ex.words) {
            end=pos;
            for (int w=0;w<5;++w) {
                size_t next=ex.text.find(' ',end);
                if (next==string::npos) {end=ex.text.size();break;}
                end=next+1;
                if (w==4) {--end;break;}
            }
        }
        string wanted=ex.text.substr(pos,end-pos);
        if (autoIndent&&!ex.words) {
            size_t indent=wanted.find_first_not_of(' ');
            if (indent==string::npos) indent=wanted.size();
            wanted.erase(0,indent);
        }
        cout << "\nTarget: " << wanted << '\n';
        while (cin) {
            s.begin();
            string got=readLine("Type  : ");
            if (!cin || got==":quit") {cout<<"Cancelled.\n";return false;}
            s.attempts+=max(got.size(),wanted.size());
            for (size_t i=0;i<min(got.size(),wanted.size());++i) {
                if (got[i]==wanted[i]) ++s.hits;
                else ++s.mistakes[wanted[i]];
            }
            for (size_t i=got.size();i<wanted.size();++i) ++s.mistakes[wanted[i]];
            if (got==wanted) {s.typed+=wanted.size();cout<<"Correct!\n";break;}
            size_t j=0;
            while (j<got.size()&&j<wanted.size()&&got[j]==wanted[j]) ++j;
            cout<<"Try again. First mismatch at character "<<j+1<<".";
            if (j<wanted.size()) cout<<" Expected: "<<label(wanted[j]);
            cout<<'\n';
        }
        pos=end+(end<ex.text.size());
        s.position=pos;
    }
    return true;
}

void showMistakes(const map<char,size_t>& mistakes) {
    vector<pair<char,size_t>> v(mistakes.begin(),mistakes.end());
    sort(v.begin(),v.end(),[](auto a,auto b){return a.second>b.second;});
    if(v.empty()) {cout<<"No mistakes!\n";return;}
    cout<<"Frequent errors: ";
    for(size_t i=0;i<min(size_t(5),v.size());++i)
        cout<<label(v[i].first)<<" x"<<v[i].second<<"  ";
    cout<<'\n';
}
void saveResult(const Exercise& ex,const Stats& s) {
    ofstream out(historyPath,ios::app);
    if(!out){cout<<"Could not save history in this directory.\n";return;}
    out<<quoted(ex.title)<<' '<<fixed<<setprecision(1)<<s.cpm()<<' '<<s.accuracy()<<' '<<s.seconds()<<'\n';
    if(!out) cout<<"History write failed.\n";
}
void practice(const Exercise& ex,bool preferRaw,bool autoIndent) {
    printTarget(ex);
    Stats s; bool done=false;
    {
        Terminal t(preferRaw);
        if(t.active()) done=runRaw(ex,s,t,autoIndent);
        else done=runLines(ex,s,autoIndent);
    }
    if(!done) return;
    cout<<"\n=== Completed! ===\n"<<fixed<<setprecision(1)
        <<"Speed: "<<s.cpm()<<" CPM";
    if(ex.words) cout<<"  ("<<s.cpm()/5.0<<" standard WPM)";
    cout<<"\nAccuracy: "<<s.accuracy()<<"%\nTime: "<<s.seconds()<<" s\n";
    showMistakes(s.mistakes); saveResult(ex,s);
    cout.unsetf(ios::floatfield);
}
void showHistory(){
    ifstream in(historyPath); string title;double cpm,acc,sec;
    vector<string> rows; double best=0,sum=0;
    while(in>>quoted(title)>>cpm>>acc>>sec){
        ostringstream row; row<<fixed<<setprecision(1)<<title<<" | "<<cpm<<" CPM | "<<acc<<"% | "<<sec<<" s";
        rows.push_back(row.str());best=max(best,cpm);sum+=acc;
    }
    if(rows.empty()){cout<<"No saved results yet.\n";return;}
    cout<<"\n=== History ===\n"<<fixed<<setprecision(1)<<"Sessions: "<<rows.size()<<" | Best: "<<best<<" CPM | Average accuracy: "<<sum/rows.size()<<"%\n";
    size_t first=rows.size()>20?rows.size()-20:0;
    for(size_t i=rows.size();i>first;--i) cout<<rows[i-1]<<'\n';
    cout.unsetf(ios::floatfield);
}
string normalize(string s){
    string text;
    for(size_t i=0;i<s.size();++i){
        char c=s[i];
        if(c=='\r') {if(i+1<s.size()&&s[i+1]=='\n')++i;text+='\n';}
        else if(c=='\t')text+="    ";
        else if(c=='\n'||(c>=32&&c<=126))text+=c;
        else return ""; // raw mode intentionally supports printable ASCII
    }
    while(!text.empty()&&(text.back()=='\n'||text.back()==' '))text.pop_back();
    return text;
}
int main(){
    bool raw=true, autoIndent=true;
    // No large dependencies or external services. Keep the console in English.
    while(cin){
        cout<<"\n========== CodeType / C++17 ==========\n"
            <<"1. Code practice\n2. English word practice\n3. Custom code from file\n"
            <<"4. Practice history\n5. Input mode: "<<(raw?"Auto / real-time":"Line mode")
            <<"\n6. Code auto-indent: "<<(autoIndent?"ON":"OFF")<<"\n0. Exit\n";
        int choice=menu("Select: ",0,6);
        if(!cin||choice==0)break;
        if(choice==1){
            for(size_t i=0;i<exercises.size();++i)cout<<i+1<<". "<<exercises[i].title<<'\n';
            int i=menu("Exercise (0 = back): ",0,int(exercises.size()));
            if(i)practice(exercises[size_t(i-1)],raw,autoIndent);
        } else if(choice==2){
            cout<<"1. Common words\n2. Advanced words\n3. Mixed words\n";
            int level=menu("Difficulty (0 = back): ",0,3);
            if(!level)continue;
            cout<<"1. 10 words\n2. 25 words\n3. 50 words\n";
            int count=menu("Length (0 = back): ",0,3);
            if(!count)continue;
            practice(randomWords(level,count==1?10:count==2?25:50),raw,false);
        } else if(choice==3){
            string path=readLine("Path to .cpp file: ");
            ifstream in(path,ios::binary);
            if(!in){cout<<"Cannot open file. Check the path and storage permission.\n";continue;}
            string data; char c;
            while(data.size()<=maxExercise&&in.get(c))data+=c;
            if(data.size()>maxExercise){cout<<"Maximum file size is 30000 bytes.\n";continue;}
            data=normalize(data);
            if(data.empty()){cout<<"Use a non-empty ASCII C++ file (no non-ASCII comments).\n";continue;}
            practice({"Custom code",data,false},raw,autoIndent);
        } else if(choice==4) showHistory();
        else if(choice==5)raw=!raw;
        else if(choice==6)autoIndent=!autoIndent;
    }
    cout<<"Goodbye!\n";
}
