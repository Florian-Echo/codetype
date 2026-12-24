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
#include <unordered_set>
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
    "the and for with you that this from have not "
    "are but all can one out use how now new "
    "get see good time day work make want take look "
    "find come know give need help keep think say tell "
    "read write name book home school room water light night "
    "right left small large long short open close first last "
    "next point line word page place world life people hand "
    "head heart mind play move game talk walk run jump "
    "start stop stay turn call learn study try show change "
    "grow live love nice happy friend family today tomorrow morning "
    "evening always often never every some many most more less "
    "only very also after before again under over between about "
    "other another each both such same here there where when "
    "while which why who what would could should into upon "
    "down away back near far high low fast slow easy "
    "hard clear black white green blue red brown yellow quiet "
    "sound music plant tree river sky cloud rain snow sun "
    "moon star earth fire wind beach travel city country road "
    "train house table chair paper pencil answer question number letter "
    "language story example simple able accept act add age ago "
    "agree air allow almost alone along already although among animal "
    "anyone anything appear apply area arrive art ask attack aunt "
    "autumn baby bag ball bank base basket bath bear beat "
    "become bed begin bell below best better bicycle big bird "
    "birth bit boat body bone border born box boy bread "
    "break bridge bring brother build burn bus business busy buy "
    "cake camera camp capital captain car card care carry case "
    "cat catch cause center century certain chance check child children "
    "choose church circle class clean climb clock clothes coat cold "
    "college color company complete continue cook cool copy corner correct "
    "cost count court cover cross cry cut dance dark date "
    "dawn dead deal dear decide deep degree delay desk develop "
    "die dinner direct dirty dog door draw dream dress drink "
    "drive drop dry during duty early east eat edge egg "
    "eight either else end enjoy enough enter even ever exact "
    "except exchange expect explain face fact fall farm father feel "
    "few field fight fill finish fish five floor flower fly "
    "follow food foot force forget form four free fresh front "
    "fruit full fun future garden gate general girl glass goal "
    "gold grade grass gray great ground group guess guide hair "
    "half happen hat hate hear heat heavy hello hide hill "
    "history hit hold hole hope horse hour human hundred hungry "
    "husband idea imagine important inside instead interest issue join joke "
    "just key kill kind king kitchen land late laugh lead "
    "leave leg lesson let level lift likely limit list little "
    "local lost loud luck lunch machine main map mark market "
    "matter mean meet member message middle milk minute miss money "
    "month mother mouth much must myself narrow nation nature nearly "
    "neat neck news nine nobody north nose note nothing notice "
    "object office oil once order outside owner pack paint pair "
    "parent part past pay peace pen perhaps person phone picture "
    "piece pink plan plane pocket poor present pretty price print "
    "private problem proud public pull push put quick quite raise "
    "reach real reason receive record rest rich ride ring rise "
    "rock roll round rule safe salt save seat second sell "
    "send serve seven shape share ship shirt shop side sign "
    "six size skin sleep smile soap soft son song soon "
    "space speak spend spring stand station step stone store street "
    "strong student subject sugar summer support sure swim system taste "
    "teach team ten thank thing third those though thousand three "
    "throw ticket tight together tool top total touch town trade "
    "traffic true trust truth two uncle unit until usual value "
    "visit voice wait wall warm wash watch way week welcome "
    "west wet wheel wide wife wild will win winter wish "
    "within without woman wonder wood wrong year young above across "
    "account active address adult apartment apple artist asleep avoid balance "
    "banana basic battle bean beauty bedroom bee beef belt bench "
    "bike bill blanket block blood board borrow bottle bottom bowl "
    "branch brave breakfast breath brush bubble button cabbage cabin cafe "
    "calendar calm candy careful carpet carrot castle ceiling chalk cheese "
    "cherry chicken choice classmate clever cloth coach coal coast coffee "
    "coin command commit common compare computer connect control cookie cotton "
    "cough cousin cow cream crowd cup curtain curve customer daily "
    "damage danger daughter debt delivery dentist design detail dictionary dish "
    "doctor double downtown dozen driver dust earn engine equal error "
    "event exam exit exercise expert empty factory fair fan fashion "
    "fat fault favorite feather fence festival finger flag flat flavor "
    "flight flour fog fork frame freedom fridge frog frozen fuel "
    "funny furniture garage gas gentle gift glove glue goat golden "
    "grain grandfather grandmother grape guard guest gum habit hallway hammer "
    "hang handle healthy height helmet hero holiday honest honey hospital "
    "hotel hunt ice inch insect island jacket jam jar jeans "
    "juice jungle knee knife lake lamp laptop leaf leather lemon "
    "lend library lie lion lip liquid load lock lonely loose "
    "lucky mail mall manager mango manner match meal mirror model "
    "modern moment motor mountain mouse museum nail native navy needle "
    "neighbor net noise normal novel nurse ocean orange ordinary oven "
    "package pan pants park partner path patient peach pepper pet "
    "photo piano picnic pie pill pillow pilot pipe pizza plate "
    "pleasure plug poem pond pool potato powder power press prize "
    "promise protect purpose purple rabbit radio railway ready recent reply "
    "report result rice roof root rope rose rubber ruler runner "
    "sail salad sauce screen seed sentence service shadow shake shelf "
    "shell shine shoe shoulder shower signal silver sister skill skirt "
    "smoke smooth snack snake sock soil soup south spoon square "
    "stairs stamp state steam stick storm straight straw stream string "
    "suit sweet symbol tail tall tank tape task tea teacher "
    "temple tent test text thin tie tiger tiny tip tired "
    "title tomato tongue tooth topic towel tower toy treasure trip "
    "truck tube tune turtle umbrella uniform useful valley vegetable village "
    "violin visitor vote wake wallet wave wax wear weight whale "
    "wheat window wing wire wise wool worker yard zebra zero "
    "a an as at be by do go he if "
    "in is it me no of oh on or so "
    "to up us we am aw my ours yours its "
    "theirs hers his them yourself himself herself themselves ourselves itself "
    "whoever whatever whenever wherever however anyway nowhere everywhere somewhere anywhere "
    "somebody anybody everybody everyone someone something everything yes maybe please "
    "sorry thanks okay goodbye hey wow really probably certainly surely "
    "mainly mostly simply quickly slowly easily clearly finally suddenly gently "
    "loudly quietly closely deeply badly nicely well worse worst least "
    "further farther aside ahead behind beside nearby around through toward "
    "towards against beyond beneath since whereas unless despite whether because "
    "therefore thus hence otherwise rather fairly highly especially exactly actually "
    "generally normally rarely sometimes usually weekly monthly yearly twice forever "
    "later earlier yesterday tonight nowadays yet still anymore too neither "
    "several fewer others own single triple whole entire particular various "
    "different similar complex difficult serious strange weird rare popular famous "
    "special natural possible impossible false shallow thick weak sharp dull "
    "rough stale hot bright pale colorful sour bitter salty spicy "
    "delicious tasty thirsty sleepy awake bored excited nervous angry glad "
    "sad shy friendly polite rude smart silly foolish unlucky careless "
    "noisy dangerous lovely handsome ugly old ancient cheap expensive closed "
    "useless final fourth fifth sixth seventh eighth ninth tenth eleven "
    "twelve thirteen fourteen fifteen sixteen seventeen eighteen nineteen twenty thirty "
    "forty fifty sixty seventy eighty ninety million billion achieve adjust "
    "admit advise afford aim apologize arrange assist bake bang bark "
    "bat bathe bend bite blame boil bounce breathe bury cancel "
    "chase cheat chew clap collect comb complain consider contain crash "
    "crawl create dare decorate deliver depend describe destroy dig disagree "
    "discover discuss divide drag edit employ encourage escape examine exist "
    "expand experience express fail feed fetch fix fold forgive freeze "
    "fry gather grab greet grin heal hire hop hug hurry "
    "hurt improve include invite judge kick kiss knock lay lean "
    "leap lick link listen lose manage march marry measure melt "
    "mend mix multiply nod offer organize pass pause peel perform "
    "pick pinch pop pour pray prefer prepare pretend prevent produce "
    "prove publish pump punch purchase quit race react recognize reduce "
    "refuse relax release remain remove rent repair repeat replace represent "
    "rescue return review risk roast rub rush satisfy search select "
    "separate settle sew shout shut sigh smell solve sort spare "
    "spell spill spin split spoil spread squeeze stare steal stir "
    "stretch strike struggle succeed suggest supply suppose surprise swallow sweep "
    "swing tap tear tend tickle trace translate treat trim twist "
    "unite unpack update urge vanish warn waste whisper whistle wipe "
    "worry wrap yell "
    ;
const string longWords =
    "beautiful wonderful important different interesting comfortable intelligent independent knowledge experience "
    "information education science technology universe discovery adventure imagination remember understand "
    "attention direction question answer confidence development communication opportunity environment responsibility "
    "friendship happiness impossible possible necessary favorite language practice exercise sentence "
    "paragraph keyboard character beginner advanced accurate accuracy efficient progress success "
    "challenge creative solution problem algorithm computer programming memory function structure "
    "variable condition iteration recursion sequence array template object integer standard "
    "compiler expression exception library collection element index operator priority performance "
    "randomization asynchronous inheritance implementation application interface documentation synchronization abandon abandoned "
    "abandonment ability abnormal aboard abolish abolition abrupt absence absent absolute "
    "absolutely absorb absorption abstract abstraction abundant abundance academic academy accelerate "
    "acceleration accelerometer acceptable acceptance accessibility accessible accident accidental accidentally accommodate "
    "accommodation accompany accomplish accomplishment accountability accountable accountant accounting accumulate accumulation "
    "accurately accusation accuse accustomed achievement acknowledge acknowledgment acquire acquisition activate "
    "activation actively activist adapt adaptation adaptive additional adequate adequately adjacent "
    "adjective adjustment administration administrative administrator admirable admiration admire adolescent adolescence "
    "adopt adoption adorable advance advantage advantageous adventurous adverse adversity advertisement "
    "advertise advertiser advertising advice advisable advisor advocate advocacy aerial aerospace "
    "aesthetic affection affectionate affirmative affirm affordable affordability aftermath agency agenda "
    "aggressive aggression agriculture agricultural aircraft airline airport aisle alarm alarming "
    "album alert algebra algebraic align alignment alike alliance allocate allocation "
    "allowance alloy alphabet alphabetical alter alteration alternate alternative altitude amateur "
    "amazing ambassador ambition ambitious ambulance amend amendment analogy analyze analysis "
    "analytics analyst analytical anatomy ancestor ancestral anchor angel angle angular "
    "animation annual annually anonymous anonymity anticipate anticipation antibiotic antibody anxiety "
    "anxious apology apparent apparently appeal appealing appendix appetite applaud appliance "
    "applicable applicant applied appoint appointment appreciate appreciation approach appropriate approval "
    "approve approximate approximation architect architecture archive arena arithmetic armor arrangement "
    "artificial artistic artwork ascend ascent ascertain ash aspect aspire aspiration "
    "assault assert assertion assess assessment asset assign assignment assimilate assistance "
    "assistant associate association assorted assume assumption astonish astonishing astronaut astronomy "
    "atmosphere atmospheric attach attachment attain attainment attempt attendance attentive attitude "
    "attraction attractive attribute attribution audience audio audit authentic authenticity authority "
    "authorize authorization autism autonomous autonomy auxiliary availability available avenue average "
    "aviation avoidance award awareness awkward background balanced bankruptcy bargain barrier "
    "baseline basement basis battery battlefield beacon behavioral belief beneficial beneficiary "
    "benefit betrayal beverage bias bilateral biological biology bizarre blend blessing "
    "boundary brainstorm brainstorming breakthrough breadth brief briefing brilliant broadband broadcast "
    "broadcaster browser budget buffer buffering builder burden bureaucracy calculator calculate "
    "calculation caliber capacity capitalism capture carbohydrate carbon career cargo carrier "
    "catalog catalogue category categorical caution cease celebrate celebration celebrity cellular "
    "cement census certificate certification chamber channel chapter characteristic characterization charity "
    "charming chart chemical chemistry childhood citizenship civilization classify classification clarity "
    "classical classroom clause clearance clerical climate clinical clinician clinic clockwork "
    "closure cluster coherent coherence coincidence collaborate collaboration collaborative collapse colleague "
    "collective collector collide collision colonial colony column combat combination combine "
    "comedy comfort commentary commercial commerce commission commitment commodity commonwealth communicate "
    "community commute compact comparable comparison compatible compatibility compassionate compel compensate "
    "compensation compete competition competitive competitor compile compilation complement completion complexity "
    "compliance compliant complicate complication component compose composition compound comprehend comprehension "
    "comprehensive compress compression comprise compromise compulsory compute computation computational concentrate "
    "concentration concept conception concern concurrent concurrency conditional conduct conductor conference "
    "confidential confidentiality configuration configure conflict conform conformity confront confrontation confuse "
    "confusion congruent congruence connection consecutive consensus consent consequence consequently conservation "
    "conservative conserve considerable consideration consist consistent consistency constitution constitutional constraint "
    "construct construction consultant consultation consult consume consumption consumer contact contamination "
    "contemporary content context continental continuity continuous contract contraction contrary contrast "
    "contribute contribution controversial controversy convenience convenient convention conventional conversion convert "
    "convey conveyor conviction cooperation coordinate coordination coordinator corporation corresponding correlation "
    "correlate corrupt corruption cosmetic counselor counseling counterfeit courage courageous courier "
    "coverage creativity creature credible credibility credit criterion criteria critical criticism "
    "critic crucial crystal cubic cultivate cultivation cultural culture curiosity curious "
    "currency curriculum customize customization cycle database deadline debate debris decade "
    "decay decent decimal decision declaration declare decline decompose decomposition decoration "
    "decrease dedicated deduction deduce defect defective defendant defense defensive deficit "
    "define definition definitive delegate delegation delete deletion deliberate deliberation delicate "
    "demand democracy democratic demonstrate demonstration denote dense density depart departure "
    "dependence dependent depict depiction deploy deployment deposit depreciation derive derivative "
    "descend descent description designer designate designation desire destination detect detection "
    "detector deteriorate deterioration determine determination developer device deviate deviation diagnosis "
    "diagnostic diagram dialogue diameter differentiate differential differentiation diffuse diffusion digestive "
    "digital dimension diminish diplomatic diplomacy directional directive directory director disability "
    "disadvantage disagreement disappear disappearance disaster discipline disclosure discreet discrepancy discrete "
    "discretion discriminate discrimination dismiss dismissal disorder dispatch displacement display disposal "
    "dispose distinct distinction distinguish distribute distribution diverse diversity divert division "
    "divorce doctrine document domain domestic dominant dominion donate donation donor "
    "doubtful download draft dragon dramatic dramatically drawbridge drought duration dynamic "
    "dynamics eager earnest ecological ecology economic economics economist economy ecosystem "
    "edition editorial educate educational efficiency elaborate elastic elasticity election electoral "
    "electricity electric electronic electronics elementary elevate elevation elite eliminate elimination "
    "emergency emission emit emotion emotional emphasis emphasize empirical employee employer "
    "employment enable enact encounter encouragement encyclopedia endurance energetic energy enforce "
    "enforcement engage engagement engineer engineering enhance enhancement enormous enroll enrollment "
    "ensure enterprise entertain entertainment enthusiasm enthusiastic entity entrepreneur enumerate enumeration "
    "environmental epidemic episode equation equilibrium equivalent equivalence era eradicate erosion "
    "essence essential establish establishment estimate estimation ethical ethics evaluation evaluate "
    "evaporate evaporation eventual eventually evidence evident evolution evolutionary evolve exaggerate "
    "examination excel excellence excellent exceptional exclude exclusion exclusive execute execution "
    "executive exhibit exhibition existence expansion expense experiment experimental expertise explicit "
    "exploit exploration explore explosion explosive exponent exponential export expose exposure "
    "extend extension extensive external extract extraction extraordinary extreme fabric fabricate "
    "fabrication facilitate facility factual faculty failure faithful familiar fascinating fashionable "
    "fatal fascination favorable feasible feasibility feature federal federation feedback fiction "
    "fictional fidelity filter filtration finance financial finite fiscal flexible flexibility "
    "flourish fluent fluency fluctuate fluctuation focus formulation formulate fossil foundation "
    "founder fraction fragment fragmentation framework franchise fraud frequency frequent friction "
    "frontier frustration fulfillment functional fundamental furious fusion galaxy gallery garbage "
    "gauge generate generation generator genetic genetics genuine geography geological geology "
    "geometry geometric gesture global globalization glorious governance government governor graduate "
    "graduation gradual grammar grammatical grand gravity gravitational guideline habitat handful "
    "handicap hardware harmony harvest hazardous hazard healthcare heritage hierarchy historical "
    "historian holistic horizon horizontal hostile hostility household humidity humble humanitarian "
    "humanity hybrid hydrogen hypothesis hypothetical identical identification identify identity ideology "
    "illustrate illustration image imaginative imitate imitation immediate immense immigrant immigration "
    "immune immunity impact implement implication implicit imply import impose impression "
    "impressive improvement incentive incident incidental inclusion inclusive income incorporation increase "
    "incremental incredible indefinitely indicator indigenous indirect individual induce induction industrial "
    "industry inevitable inexpensive infancy inference infer infinite infinity inflation influence "
    "influential inform informal infrastructure ingredient inhabit inhabitant inherent inherit initiate "
    "initiative inject injection injury inner innovation innovative input inquiry insert "
    "insertion insight inspect inspection inspector inspire inspiration install installation instant "
    "instantaneous institution institutional instruction instructor instrument instrumental insurance integrate integration "
    "integral integrity intellectual intelligence intend intense intensity intensive intention interact "
    "interaction interactive intercept interception interchangeable interdisciplinary interfere interference interleave intermediate "
    "internal international interpret interpretation interpreter interrupt interruption interval intervene intervention "
    "interview intimate invalid invasion invent invention inventory inverse invest investigation "
    "investigator investment invisible invitation invoke invocation involve involvement irregular isolate "
    "isolation iterative itinerary jeopardy journal journalism journalist judicial judgment junction "
    "jurisdiction justify justification kinetic kingdom laboratory landscape latitude launch leadership "
    "lecture legacy legal legislation legislative legitimate leisure length liberty license "
    "lifetime lightning likelihood limitation linear linguistic literature literacy literal literally "
    "litigation locate location logical logic logistics longitude loop loyalty magnetic "
    "magnitude maintain maintenance majority malfunction management mandatory manifest manipulation manipulate "
    "manual manufacture manufacturer manufacturing manuscript margin marginal maritime marketing mathematics "
    "mathematical matrix mature maturity maximum meaningful measurement mechanism mechanical mechanic "
    "mediation medical medication medicine medieval mental mention mentor merchandise merit "
    "merge merger metabolism metaphor metaphorical method methodology metric microchip microphone "
    "microscope microscopic migrate migration military mineral minimal minimum minority miracle "
    "miscellaneous mission mixture mobile mobility moderate modification modify modular module "
    "molecular molecule momentum monitor monopoly monotonic morality moreover mortgage motion "
    "motivate motivation multimedia multiplication municipal mutual mysterious narrative national navigate "
    "navigation negative negotiate negotiation network neural neuron neutral neutrality nevertheless "
    "nomination nominee nominal normalize normalization notable notation notification notify notion "
    "notorious nuclear numerous numerical numerator nutrition nutritional objective obligation obligatory "
    "observation observe observer obstacle obtain obvious occupation occupational occupy occurrence "
    "oceanic offset omission omit opaque operational operation opinion opponent opposition "
    "optical optimize optimization optimal option optional oracle orbit orbital organic "
    "organization orientation originate origin original originality outcome output outrage overflow "
    "overhead override oversight overtime overview oxygen parallel parameter partition particle "
    "participate participation partnership passage passive password patch pattern peculiar penalty "
    "penetrate penetration perception perceive percentage percentile periodic periodical permanent permission "
    "permit persist persistence persistent personality perspective persuasive persuade pharmaceutical philosophy "
    "philosophical physical physics physician pioneer placement platform plausible pleasant pledge "
    "polar polarity policy polygon polynomial populate population portable portrait position "
    "positive possession possibility postal potential practical practitioner precise precision predict "
    "prediction predictable prefix preliminary premium preparation preserve preservation president presidential "
    "pressure prestige prevalent prevention primary primitive principal principle privacy probability "
    "probable procedure proceed process processor producer product production productive productivity "
    "profession professional profile profit profitable program programmer progression progressive prohibit "
    "prohibition project projection prominent promote promotion proof propagate propagation proportion "
    "proportional proposal propose prosecutor prospect protective prototype protocol proton psychology "
    "psychological publication publicity publisher punctual punctuation pursuit qualification qualify qualitative "
    "quantitative quantum query queue radiation radical radius random randomness rank "
    "ranking rational rationale reaction reactor realistic reality realm rearrange reasonable "
    "reasoning receipt receiver reception receptor recession recognition recommend recommendation reconstruct "
    "reconstruction recovery recreate recreation recruit rectangle rectangular recursive redundant redundancy "
    "reference referendum refine refinement reflect reflection reform refresh refugee refund "
    "refusal regard register registration regression regulate regulation regulator rehabilitation reinforce "
    "reinforcement reject rejection relate relation relative relationship relaxation relevant relevance "
    "reliability reliable relief religion religious remainder remarkable remedy remote removal "
    "renew renewal rental replacement replicate replication representation representative reproduce reproduction "
    "republic request requirement research researcher resemble reserve residence residential resident "
    "residual resolution resolve resource respective respond response responsive restrict restriction "
    "resume retail retain retention retrieve retrieval revenue reverse reversal revision "
    "revolutionary rhetoric rhythm rigorous rigidity robot robotic robotics rotation routine "
    "royal rural sacrifice salary sample sampling satellite satisfaction scale scanner "
    "scenario schedule scholarship scientific scientist scope screening script scrutiny secondary "
    "secretary sector segment segmentation selection selective sensor sensitivity sentimental sequential "
    "serial serialization server session settlement severity shareholder shift shortage significant "
    "significance similarity simulate simulation simultaneous simultaneously skeptical skepticism society societal "
    "sociology software solar solid solidarity solvable sophisticated source sovereign sovereignty "
    "specialization specialize specification specify specimen spectrum sphere spherical sponsorship spontaneous "
    "stability stabilize statistic statistical statistics status stationary steel stimulus storage "
    "strategy strategic strengthen structural structuralism submit submission subscribe subscription substitute "
    "substitution subtle subtraction subsequent substantial substantially succession successive successor sufficient "
    "sufficiently suffix suggestion supervise supervision supervisor supplement supplemental supreme surface "
    "surgeon surgery surgical surplus survey survival sustainable sustainability switch symmetrical "
    "symmetry syndrome syntax synthesis systematic tangible target taxation taxpayer technical "
    "technician technique technological telescope television temperature temporal temporary tendency tension "
    "terminal terminate termination territory testimony texture theoretical theorem theory thermal "
    "thermodynamic thermodynamics threshold tolerance tolerate topology totality tournament tourism toxic "
    "toxicity trajectory transaction transcript transcription transfer transform transformation transition translation "
    "transmission transmit transparency transparent transport transportation trauma treasury treaty triangle "
    "triangular trigger trillion tropical trustworthiness tutorial typography ultimate ultraviolet underestimate "
    "undergo undergraduate underlying undermine undertake undertaking uniformity unilateral unique uniqueness "
    "universal university unknown unlimited unprecedented unstable unusual upgrade upload urban "
    "utility utilization utilize vacuum valid validation validity valuable variance variant "
    "variation variety vector velocity venture verification verify version vertical vessel "
    "veteran viable vibration victory virtual virtue visible vision visual visualize "
    "visualization vital vocabulary voluntary volunteer voting vulnerable vulnerability warranty wavelength "
    "welfare widespread withdrawal witness worthwhile workplace worldview yield zinc "
    ;

const string historyPath = "codetype_history.txt";
const string recentWordsPath = "codetype_recent_words.txt";
const size_t recentWordLimit = 500;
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
// Remember generated words across rounds and normal program restarts.
vector<string> loadRecentWords() {
    ifstream in(recentWordsPath);
    vector<string> words; string word;
    while (in >> word) {
        if (!word.empty() && word.size() <= 40 &&
            all_of(word.begin(), word.end(), [](char c){ return c >= 'a' && c <= 'z'; })) {
            words.erase(remove(words.begin(), words.end(), word), words.end());
            words.push_back(word);
            if (words.size() > recentWordLimit) words.erase(words.begin());
        }
    }
    return words;
}
Exercise randomWords(int level,int count) {
    vector<string> pool = splitWords(level==2 ? longWords : commonWords);
    if (level==3) {
        auto extra=splitWords(longWords);
        pool.insert(pool.end(),extra.begin(),extra.end());
    }
    sort(pool.begin(),pool.end());
    pool.erase(unique(pool.begin(),pool.end()),pool.end());
    static vector<string> recent=loadRecentWords();
    static mt19937 rng(random_device{}());
    unordered_set<string> excluded(recent.begin(),recent.end());
    vector<string> available;
    for (const auto& word : pool)
        if (!excluded.count(word)) available.push_back(word);
    shuffle(available.begin(),available.end(),rng);
    // If a future smaller pool runs out, reuse its oldest eligible words first.
    unordered_set<string> eligible(pool.begin(),pool.end());
    for (const auto& word : recent) {
        if (available.size() >= static_cast<size_t>(count)) break;
        if (eligible.count(word)) available.push_back(word);
    }
    string text;
    size_t length = min(static_cast<size_t>(count),available.size());
    for (size_t i=0;i<length;++i) {
        if (i) text+=' ';
        const auto& word=available[i];
        text+=word;
        recent.erase(remove(recent.begin(),recent.end(),word),recent.end());
        recent.push_back(word);
    }
    if (recent.size()>recentWordLimit)
        recent.erase(recent.begin(),recent.end()-recentWordLimit);
    ofstream out(recentWordsPath);
    if (out) for (const auto& word : recent) out<<word<<'\n';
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
