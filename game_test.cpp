#include <bits/stdc++.h>
#include <iostream>
#include <conio.h> 
#include <chrono>  
#include <windows.h>
using namespace std;

map<string, string> generateHealthBar(int current, int max, int width) {
    int filled = current * width / max;
    string bar = "<";
    for (int i = 0; i < width; i++) {
        if (i < filled)
            bar += "=";
        else
            bar += "-";
    }
    bar += ">";

    int percent = current * 100 / max;

    map<string, string> result;
    result["bar"] = bar;
    result["percent"] = to_string(percent);

    return result;
}


typedef struct gridnode_g {
    char value; 
    bool visited;
    pair<long, long> parent; 
} GRIDnode;

struct Graph {
    GRIDnode* grid;
    long row, col;
    pair<long, long> start, end; 
    queue<pair<long, long>> step;

    void init(long r, long c) {
        row = r; 
        col = c; 
        grid = (GRIDnode*)malloc(sizeof(GRIDnode) * row * col);
        for (long i = 0; i < row * col; i++) {
            grid[i].value = '-';
            grid[i].visited = false;
        }
    }

    long idx(long r, long c) {
        return r * col + c;
    }

    void set_point(long r, long c, string cmd) {
        if (cmd == "start") {
            grid[idx(r, c)].value = 'e';
            start = {r, c};
        } else if (cmd == "end") {
            grid[idx(r, c)].value = 'c';
            end = {r, c};
        } else if (cmd == "obstacle") {
            grid[idx(r, c)].value = '#';
        }
    }

    void print() {
        for (long r = 0; r < row; r++) {
            for (long c = 0; c < col; c++) {
                cout << grid[idx(r, c)].value << " ";
            }
            cout << "\n";
        }
    }

    void print_hide() {
        for (long r = 0; r < row; r++) {
            for (long c = 0; c < col; c++) {
                if (grid[idx(r, c)].value == '+' || grid[idx(r, c)].value == 'o') cout << '-' << " ";
                else cout << grid[idx(r, c)].value << " ";
            }
            cout << "\n";
        }
    }

    bool is_valid(long r, long c) {
        return r >= 0 && c >= 0 && r < row && c < col;
    }

    void bfs() {
         while (!step.empty()) {
            step.pop();
        }
        queue< pair<long, long> > q;
        q.push(start);
        grid[idx(start.first, start.second)].visited = true;

        long dr[4] = {-1, 1, 0, 0}; 
        long dc[4] = {0, 0, -1, 1}; 

        bool found = false; 

        while (!q.empty() && !found) {
            int level_size = q.size(); 
            for (int i = 0; i < level_size; i++) {
                auto current = q.front(); q.pop();
                long r = current.first;
                long c = current.second;

                for (int d = 0; d < 4; d++) {
                    long nr = r + dr[d]; 
                    long nc = c + dc[d]; 

                    if (is_valid(nr, nc)) {
                        GRIDnode &next = grid[idx(nr, nc)];
                        if (!next.visited) {
                            next.visited = true;
                            if (next.value == '#') 
                                continue;

                            next.parent = {r, c};
                            q.push({nr, nc});

                            if (next.value != 'c') 
                                next.value = '+';

                            if (nr == end.first && nc == end.second)
                                found = true; 
                        }
                    }
                }
            }
        }
        
        if (found) {
            vector<pair<long, long>> tmp;
            pair<long, long> cur = end, prev;
            tmp.push_back(cur);
            while (cur != start) {
                prev = grid[idx(cur.first, cur.second)].parent;
                if (prev == start) break;  
                tmp.push_back(prev);
                if (grid[idx(prev.first, prev.second)].value != 'e')
                {
                    grid[idx(prev.first, prev.second)].value = 'o';
                }
                
                cur = prev;
            }
            reverse(tmp.begin(), tmp.end());
            for (auto &p : tmp) step.push(p);
        }
    }

    void reset_bfs_state() {
        for (long r = 0; r < row; r++) {
            for (long c = 0; c < col; c++) {
                GRIDnode &cell = grid[idx(r, c)];
                if (cell.visited == true)
                {
                    cell.visited = false;
                    cell.parent = {-1, -1};
                    if (cell.value == '+' || cell.value == 'o') {
                        cell.value = '-'; 
                    }
                }
            }
        }
    }

    void movement(char user,char key) {
        long nr, nc;
        if (user == 'c') {
            nr = end.first;
            nc = end.second;
        } else if (user == 'e') {
            nr = start.first;
            nc = start.second;
        } else {
            cout << "Invalid user\n";
            return;
        }
        GRIDnode &now = grid[idx(nr, nc)];
        if (key == 'w')
        {
            if (is_valid(nr-1, nc) && grid[idx(nr-1, nc)].value != '#')
            {
                if (user == 'c') {
                    if (grid[idx(end.first, end.second)].value != 'e')
                    {
                        grid[idx(end.first, end.second)].value = '-';
                    }
                    end = {nr-1, nc};
                } else if (user == 'e') {
                    if (grid[idx(start.first, start.second)].value != 'c')
                    {
                        grid[idx(start.first, start.second)].value = '+';
                    }
                    start = {nr-1, nc};
                }
                grid[idx(nr-1, nc)].value = user;
            }
        } else if (key == 'a')
        {
            if (is_valid(nr, nc-1) && grid[idx(nr, nc-1)].value != '#')
            {
                if (user == 'c') {
                    if (grid[idx(end.first, end.second)].value != 'e')
                    {
                        grid[idx(end.first, end.second)].value = '-';
                    }
                    end = {nr, nc-1};
                } else if (user == 'e') {
                    if (grid[idx(start.first, start.second)].value != 'c')
                    {
                        grid[idx(start.first, start.second)].value = '+';
                    }
                    start = {nr, nc-1};
                }
                grid[idx(nr, nc-1)].value = user;
            }
        } else if (key == 's')
        {
            if (is_valid(nr+1, nc) && grid[idx(nr+1, nc)].value != '#')
            {
                if (user == 'c') {
                    if (grid[idx(end.first, end.second)].value != 'e')
                    {
                        grid[idx(end.first, end.second)].value = '-';
                    }
                    end = {nr+1, nc};
                } else if (user == 'e') {
                    if (grid[idx(start.first, start.second)].value != 'c')
                    {
                        grid[idx(start.first, start.second)].value = '+';
                    }
                    start = {nr+1, nc};
                }
                grid[idx(nr+1, nc)].value = user;
            }
        } else if (key == 'd')
        {
            if (is_valid(nr, nc+1) && grid[idx(nr, nc+1)].value != '#')
            {
                if (user == 'c') {
                    if (grid[idx(end.first, end.second)].value != 'e')
                    {
                        grid[idx(end.first, end.second)].value = '-';
                    }
                    end = {nr, nc+1};
                } else if (user == 'e') { 
                    if (grid[idx(start.first, start.second)].value != 'c')
                    {
                        grid[idx(start.first, start.second)].value = '+';
                    }
                    start = {nr, nc+1};
                }
                grid[idx(nr, nc+1)].value = user;
            }
        }
    }
};


// Menu -> Real time loop -> Combat
int main() {
    srand(time(0));
    system("chcp 65001"); // Set UTF-8 (for the ASCII art)

    Graph g;
    

    // 1. Menu & Map setup
    system("cls");
    cout << "--------========= FIGHTING MIKU =========---------\n";
    cout << "INSTRUCTIONS:\n";
    cout << "- You are 'c' (Player). Miku is 'e' (Enemy).\n";
    cout << "- Traverse using 'w', 'a', 's', 'd' without pressing Enter.\n";
    cout << "- Press 'p' to peek at Miku's pathfinding path.\n";
    cout << "- Miku moves 1 step every 2.5 seconds. Everlaping will trigger fight sequence.\n";
    cout << "- In battle, Miku has 180 max health and you have 120 max health.\n";
    cout << "- Obstacles are marked as '#'.\n\n";
    
    cout << "Press 'e' to start escaping with Default Map.\n";
    cout << "Press 'm' to create a Custom Map.\n";

    bool in_menu = true;
    while(in_menu) {
        if (_kbhit()) {
            char key = _getch();
            if (key == 'e' || key == 'E') {
                // Default map
                g.init(10, 10);
                g.set_point(6, 0, "start");
                g.set_point(3, 5, "end");
                g.set_point(6, 2, "obstacle");
                g.set_point(5, 1, "obstacle");
                g.bfs();
                in_menu = false;
            } 
            else if (key == 'm' || key == 'M') {
                // Custom map
                system("cls");
                cout << "=== CUSTOM MAP SETUP ===\n";
                cout << "Enter grid size n (creates an n x n grid, max 20): ";
                
                int n;
                cin >> n;
                if (cin.fail() || n < 2 || n > 20) {
                    cin.clear();
                    cin.ignore(10000, '\n');
                    cout << "Invalid size. Defaulting to 10x10.\n";
                    n = 10;
                    Sleep(1500);
                }

                g.init(n, n);
                // 0-indexed grid, so Miku at (0,0) and player at (n-1, n-1)
                g.set_point(0, 0, "start");
                g.set_point(n-1, n-1, "end");

                cout << "\nMap initialized to " << n << "x" << n << ".\n";
                cout << "Miku (e) spawns at 0 0. You (c) spawn at " << n-1 << " " << n-1 << ".\n";
                cout << "Type the coordinates of obstacles (row col) separated by space.\n";
                cout << "Example: 2 4\n";
                cout << "Type '0 0' or '" << n-1 << " " << n-1 << "' to finish and start the game.\n\n";

                while(true) {
                    int r, c;
                    cout << "> Obstacle Coord: ";
                    cin >> r >> c;

                    // Handle bad input (letters instead of numbers)
                    if (cin.fail()) {
                        cin.clear();
                        cin.ignore(10000, '\n');
                        cout << "Invalid input\n";
                        continue;
                    }

                    // Exit on 0 0 or n-1 n-1
                    if ((r == 0 && c == 0) || (r == n-1 && c == n-1)) {
                        cout << "Starting game!\n";
                        Sleep(1000);
                        break;
                    }

                    // Check bounds
                    if (r >= 0 && r < n && c >= 0 && c < n) {
                        g.set_point(r, c, "obstacle");
                        cout << "Placed '#' at (" << r << ", " << c << ")\n";
                    } else {
                        cout << "Out of bounds!\n";
                    }
                }
                
                g.bfs();
                in_menu = false;
            }
        }
        Sleep(50);
    }

    // Clear any leftover newlines in the input buffer before starting real time traversal
    while (_kbhit()) _getch(); 

    // 2. Real time loop and traversal call
    system("cls"); 
    g.print_hide(); 

    bool trace_path = true;
    auto last_enemy_move = std::chrono::steady_clock::now();

    while (trace_path) {
        if (_kbhit()) {
            char moveset = _getch(); // get the pressed key instantly
            
            if (moveset == 'w' || moveset == 'a' || moveset == 's' || moveset == 'd') {
                g.movement('c', moveset);
                g.reset_bfs_state();
                g.bfs(); 
                
                system("cls"); 
                g.print_hide(); // Clean map printed, no text!
            } 
            else if (moveset == 'p') {
                system("cls");
                g.print(); // Show bot path
                // The path stays until Miku or the Player moves!
            }
        }

        if (g.start == g.end) {
            cout << "\nMIKU ENCOUNTERED! PREPARE FOR COMBAT!\n";
            Sleep(1000); // 1 second transition
            trace_path = false;
            break;
        }

        // Enemy movement
        auto current_time = std::chrono::steady_clock::now();
        auto past_time = std::chrono::duration_cast<std::chrono::milliseconds>(current_time - last_enemy_move).count();

        // Miku moves every 2.5 seconds (2500 milliseconds)
        if (past_time >= 2500) {
            if (!g.step.empty()) {
                pair<long, long> next_step = g.step.front();
                g.step.pop();

                long r_e = next_step.first - g.start.first;
                long c_e = next_step.second - g.start.second;

                char moves = ' ';
                if (r_e == -1 && c_e == 0) moves = 'w';
                else if (r_e == 0 && c_e == -1) moves = 'a';
                else if (r_e == 1 && c_e == 0) moves = 's';
                else if (r_e == 0 && c_e == 1) moves = 'd';

                if (moves != ' ') {
                    g.movement('e', moves);
                    
                    system("cls"); 
                    g.print_hide(); // Clean map printed, no text!
                }
            }
            last_enemy_move = std::chrono::steady_clock::now();
        }

        if (g.start == g.end) {
            cout << "\nMIKU ENCOUNTERED! PREPARE FOR COMBAT!\n";
            Sleep(1000); // 1 second transition
            trace_path = false;
            break;
        }

        Sleep(50);
    }
    
    free(g.grid);

    // 3. Battle logic
    system("cls"); 

    const int e_maxHealth = 180, p_maxHealth = 120, barWidth = 60;
    int e_currentHealth = 180, p_currentHealth = 120;
    int e_win=0, p_win=0, err=0, p_skill=0, p_attack=0, e_skill=0, e_energy=100, p_energy=100;

    // ASCII ART DEFINITIONS
    string ascii_top = R"(
    爪 讠长 ㄩ
          /＾>》, -―‐‐＜ ＾}
        ./:::::/,≠´:::::;::ヽ.
        /:::::〃:::::::／}::丿ハ
      ./:::::::i{:::／　ﾉ／ }::} 　.ᐟ.ᐟ)";
      
    string ascii_bot = R"(    ./:::::::::|ﾉﾍ.{､　 ヮ_.ノﾉイ
    |::::::::::| ／,}｀ｽ/￣￣￣￣/
    |::::::::::|(_:::つ/　 　 /
          ￣￣￣￣￣＼/＿＿＿＿/)";

    string art_encounter = ascii_top + "\n      /::::::::瓜イ⸝⸝O　 ´ O,'ﾉ　< Heh, I got you in my sight!\n" + ascii_bot;
    string art_win       = ascii_top + "\n      /::::::::瓜イ⸝⸝O　 ´ O,'ﾉ　< woah I WIN!!111!! \n" + ascii_bot;
    string art_lost      = ascii_top + "\n      /::::::::瓜イ⸝⸝O　 ´ O,'ﾉ　< woah I lost I guess ... \n" + ascii_bot;
    
    string ascii_art2 = R"(
　　　　　　　　　　　　　　 　　.　　-‐…‐-　 ..,_　　 　　____
　　　　　 　 　 　 　  　  i㌻'´　　　　　　　 ｀丶、 /:/:∧
　　　　　　　　　　 　   　 　 　 　 i 　 　 .　.　../:/:/　 __
　　　　　　　　　  　  /　　　ｉ￤ . . ｉ ￤. . . .:____厶=-‐=＝=‐-　 _
　 　 　 　 　 　  　 / 　 　 .|｜!. . .|　|.｜.i　 : Ｖﾑ=- 　‐…‐-　　.,_｀丶
　　　　　　　　 　  ′　　ｉ :|｜i . :｜ |_｣__|. ｉ . : Vﾑ　..,_　　　｀丶::.
.　　　 　 　 　  　 ;　　　 i:Τ|八. :｜ |.ﾉ　|.八 . j.￤Ｖﾑ//｀ヽ、　 　::、 _,,..　　　　　..._＿____
　　　　　　　　　   {八 　:j灯心　＼|　'て]心Y∨. : . |ｉ.　 ｀、＼　　　　__ﾆ:、　_,,.. 　-‐=＝冖冖＝=‐- 　..,,_
.　　　 　 　 　 　  { i个ト､ vツ ,　　 　 V^ツﾉ/ . . ｉ |　　　、 ｀　.,,__,,..ﾆ=-‐、^´‐-=ﾆ..,,___ -‐=＝＝=‐-　 ｀` : .
　　　　 　 　 　  　  И:.:i ' '　　　　 　 　 ' ' / ,:　}　       ｀ﾆ=-‐　　　　￣＼ 　 　 　 　 　 　 ー‐…‐-..,,_ 　｀ヽ
　　 　 　 　 　 　  　 | i八　　 ⅴ　 ,　　 　 イj／　 ＾ﾝ　　　　　　　　　　　　 　 　 ＼　　　　　　　 　 　 　 　 　 ー- ミiト､ :.
　　　　　　　　　 　 ｛｀＾ﾆ辷ｭ　　 ´　　　_.イ｀¨ﾆ¨´＼　　　　　　　　　　 　 　 　 　 　 　 丶、　　　　　　 　 　 　 　 　 　 　:,:､
　　　　　 　 　 　 　 　 　 　 `  __,,.　´ |,ﾉ　　 ＼ : .｀: 、　　　　　　　　　　　　　　　 　｀..,,___,,..　　　　　　　　　　　}　＼
　　　　　　　　　　　　　　_　 ｧ'´|　　 　 ／^:､_ 　 　 　: . :｀　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　 　 ′　　 ,
　　　　　　　　　　　　　;´　/　{.｣_,,..　　/厶ﾆ.._　　　 . : . 　: .､　　　　　　　　　　　　　　　　　　　　　　　　 　 　 　       ／　　 ｝
　　　　　　　　　　　 　 {　厶／ 7|　rxｸ ／/ 　 　 ｀ 　　＼ . : __,,.｀ﾆ=--‐…‐-　 _　　　　　 　 　 　 　 Л　　　　　 　 　  ノ
　 　 　 　 　 　 　 　 　 ∨　|__,/｜__,／　/　　 　 　 　 ｀`￢=;::r‐-=ﾆ二　 ..,,__‐‐-｀ミメ､　　　 　 　/／
　　　　　　 　 　 　 　 . '′/ ∥ 〉　　　　　′　　　　　　　　　　} }.::.::.::.::.:｀^Ｔi冖 ｒ‐--‐ _…―--‐　 ∠二つ
　　　　　 　 　 　 　 /　　/:::;′rｬｾ冖 ｛　　 　 ..,,___　　　　_ﾉｿ.::.::.::.::.::.::.L上⊥!＋┴｀ヽヽ　_,／⌒´
.　　　　　　 　 　 　 { 　 :::/　　 …‐┘.: . : : /::::....._⌒'く.::.::.::.::.::.::.::.::.::.::.::｝｝ {
　　　　　　　　 　 　 :,　ｉ::| 　 　 　 . . ､　/:.::.::.::.｀^‐-｀ﾆ=‐-_　　..,,_.::.::.::.::.::.｝ﾄ､＼
　　　　　　　　　　 　 ＼|: i |　　　. . . : ＼/　＼.::.::.::.::.::.::.::.::.::.::.::.:..｀ヽ 　ノﾝ　　┘
　　　　　　　　　　　　　|: i |　　　 　  　  ＼]_　　＼.::.::.::.::.:::.::.}／　 　 ｀　‐---ヤ^´
.　　　　　　　 　 　 　  |:::|　　　 　 　　 　｛　　 　 丶、.::.::.::::.::;ﾉ　　　　　　　　　
　　　 　 　 　 　 　 　  |ii||　　　　　　　　 　:、 　 　 　 ｀　‐--‐ '^´　　　　　　　　 　
　　　　　　　　　　　　　｛ :｛ 　 　 　 　 　 　 　 ＼　　
    )";
    string ascii_art3 = R"(
　　　　　　　　　　　　　　　　　,《///《≫　´￣￣ヽミ~ .   《//》ｘ
　　　　　　　　　　　　　 　 　 ,《//≫´ 　　　　　　 ー=ミ \《//》'⌒丶　 　 　 　 (⌒ヽ
　　　　　　 　 　 　 　 　 .　≪》'／　　　　　 　 　＼ー=ミ《//》'　  ＼　　　　 　） 　⌒)
.　　　　　　　 　 　 　  '／　 //〃　/　￤　　i　 、　＼ｰ=《//,《 　 　 ＼　　　 （￣￣
　　　　　　　　　 　  ／／　　//,/ 　 ′_｣j_　 | 　 ＼　＼/》//》　 　 　 ’ ,　 　 ）
　　　　　　　　　　 　 　 　 /ｲ/'　ｉ '/八　　| ＼ ⌒＼　　∨/l《∧ 　 　  : : ’，
　 　 　 　 　 　  / / 　 　/: :|/　│,__　＼　|　 ＼ ＼　i|'/|≫ﾍ　 　      : :‘
　　　　　　　　  ′　　　　   : /｝  j {´クﾊ　＼|　　_,.＼　 ｉい|'/| ，      　 : : ，
　　 　 　 　 　 { 〃　　　:::　 { |j八弋::ﾉ　　　´⌒~ ﾘゝ|Ｎi|'/}　 　‘，　    : : :’
　　 　 　 　 　  ∨　 　 :::/ 　 ‘,i ﾊゝ　　　'　　　 /八|_,｣ﾚ'′ 　     ， 　  　 : : }；
　　　　　　　　　　　 　:::′　    ‘八 人　　 {ヽｰ 　'//　/¨ﾘ　　　  }　　 : : : :八
　 　 　 　 　 　′ 　 :::　 　  　 ＼{ﾍ: :个: | }　 イ/:://　　　　   　′ 　  : :/　 ’　 ｝
　　　　　　　　j　 　 :::{ 　  　 　 　＼い i| { /^｝|{::ｲ＿_,,..- ､/ 　　 　  : :′　,
　　　　　　　　！ 　  ::ﾘ　 　 　  ''¨￣ﾊ   Ⅵ  ｀勹 イ乂 |厂|}　　　∨ 　 　 　  /　 /
　　 　 　 　 　‘　　:::八　　 　　/　 　/八/ |　 二}/八   !} |}　　 /　　　　: :/ （
　　　　　　　　 ‘,　::::′ 、　　 /　　 /　{厶|　 しｲi　∧ i|]　|}　　　　　 : :/
　　　 　 　 　    : ::{::::＼　/　　 /　　//}　　八∨　  Ⅵ}　|}　 ′　　　: :′
　 　 　 　 　 　 　 ＼い:::::  ∨'⌒∨　／{{/ 　./＼＼　　 )　_乂}　/　/ : : ／
　　　　 　 　 　 　 　 ヽ＼::: Ｖ⌒7／:::八　  /::＼ヽ　 　　 Ｙ/: :/ : :〃
　　　　　　　　 　 　 　 ）:: ｝:::｛::::::∨:::::: ｝｝　　}{: :｛ : :/{{
    )";
        string ascii_art4 = R"(
　　　　　　　　　　　　　　　　　　　　　　　　　　 　　　　  ）
　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　ヽ　異議あり！！
　　　　　　　　　　　　　　　　　　 ,ﾍ　　　　　　　 　.へ　　　 ）
　　　　　　　　　　　　　　　　　,.'　 〉=γ、 ≫'´V` ､'　　 ＼　`ｖ'⌒ヽ／⌒ヽ／__ ,. ‐-.. _
　　　　　　　　　　　 　 　 .　'´ 　  //〃／/  , ､　 ＼､. 　  ＼　　　　　　 _,ィ７／　__｀` ｰ- 、
　　　　　　　 　 　 　 ,　'´　　　　// ｒ’ /  /　 ＼  ＼::　  ヽ〉 ＼　_ｘ==////　　　ゝヽ￣ヽ　ｰ- '
　　　　　 　 　 　 ,. '´　　　　　/ /´》i/  /⌒\ ､  ﾏ      ∧`.トヾ::　.ｘ＜///////!　、_ヽ'ﾉ_.〉
　　 　 　 　 　 ／　 　 　 　 　./ {ﾟ_}| ﾄﾚｲ ιﾉ ` V ,_ﾄ､ |ﾐ-ゝ ,ｘ＜//////////|ｘ｀＞､..ﾉ=┘
　　 　 　 　／　　　　　　 　::/　　 ヾｔ λﾄ　　　､  ιﾘλ!＞升////////////∧////|
　　　　　／ 　 　 　 　　 :::/　　　　　 ｘ`  (￣) νィ´//////////////////X,//|
　　　　／ 　 　 　　 　 :::/　　　　　　　　ﾉ` ､ 　彳'´　V///////ZZ≫=――===''''''´ ＞ ､
　 　, '　　　　　　　::::/　　　　　　 _i＜_ｒ'￣ｲ　 　.:У´￣￣ ､::::　　　　　　　　＞ ､
　　/　　　　　　　　::::/ 　 　 　　 '",. |,ｲ_λ/ | 　::／　　　　＼:::::::: 　　　　　　 ＞ ､
　/　　　　　　　　:::::/　　　　   /,.ィ　/　|　==Ｖ　/　　　　　　＼:::::::::::::　　　　　　 ` ､
)";
        string ascii_art5 = R"(
　　　　　　　  ┌──────────────┐
　　　　　　　  |　　 　 　    .|
　　　　　　　　 |　 　　　 　   |
　　　　　　 ﾍ　,-‐‐-ｧﾍ　　　　  |
　　　 　ｧ'´　》:::::ト、ヽ |────┘
. 　　　/ ::彳rｸ／ } |　＼ﾍ＼
　 　 ∧  :::匸） ┃ }ﾉ ┃ {／.|
　　 ∧  ::: ゞ弋｀｀ ｀人 | |
　　 | ::::|　 ﾚ个ーヤ く  | |
　　 | ::: |　　/ ,不、__〃｀ヽ
　　 |:::.|　 ,' ﾒ ┤  ﾊ　乂;;;}
　　 |:::|　／ ７|  | |｀ヽ､_ノ
　　ｊ::|  ／_/;;|  |=|:    | |
-=彡 ::|　＾⌒ゝ;匕 ｲヽｲ     | |
::::::.|　　　　ﾄ 7 ﾄ 7:＼   | |
::::: ﾉ　　　　 ﾚ′ ｌ人:::彡' | | 
)";

    string current_ascii_art = art_encounter;
    string battle_log = "A wild Miku appears!";

    while (e_win == 0 && p_win == 0) {
        system("cls");

        // 1. renders health bar
        cout << "Miku\n";
        map<string, string> healthData2 = generateHealthBar(e_currentHealth, e_maxHealth, barWidth);
        cout << healthData2["bar"] << " " << healthData2["percent"] << "%\n";
        
        cout << "Player\n";
        map<string, string> healthData = generateHealthBar(p_currentHealth, p_maxHealth, barWidth);
        cout << healthData["bar"] << " " << healthData["percent"] << "%\n\n";

        // 2. Renders ASCII art & BATTLE LOG
        cout << current_ascii_art << "\n\n";
        cout << "[BATTLE LOG] " << battle_log << "\n";

        if (err == 1) cout << "Input invalid, repeat the turn!\n";
        if (err == 2) cout << "Insufficient energy, repeat the turn!\n";
        err = 0;
        battle_log = ""; // Reset log for next turn

        // 3. Player options
        if (p_skill == 1) {
            cout << "\nYou are charging your Delayed Punch! Skipping turn...\n";
            p_attack = 3;
            p_skill = 0;
            Sleep(2500); 
        } else {
            Sleep(3000); 
            cout << "\nPlayer energy is: " << p_energy << "\n";
            cout << R"(
Choose One of this option:
1. Smash -- 0 energy (30 damage)
2. Delayed punch -- 30 energy (20 damage this turn, 65 damage next turn. Skip next turn)
3. Heal -- 50 energy (gain 80 health)
4. Dodge -- 0 energy
5. Regain energy (70 energy)
= )";
            int a;
            cin >> a;

            if (cin.fail()) {
                cin.clear(); 
                cin.ignore(10000, '\n'); 
                a = 0; 
            }

            if (a == 1) {
                p_attack = 1;
            } else if (a == 2) {
                if (p_energy < 30) { 
                    err = 2; 
                    battle_log = "You failed to use Delayed Punch!"; 
                    continue; 
                }
                p_attack = 2; 
                p_skill = 1; 
                p_energy -= 30;
            } else if (a == 3) {
                if (p_energy < 50) { 
                    err = 2; battle_log = "You failed to Heal!"; continue; 
                }
                p_currentHealth += 80; 
                p_energy -= 50;
                if (p_maxHealth < p_currentHealth) p_currentHealth = 120;
                battle_log += "You healed for 80 health! ";
            } else if (a == 4) {
                p_skill = 2;
                battle_log += "You prepare to dodge! ";
            } else if (a == 5) {
                p_energy += 70;
                if (100 < p_energy) p_energy = 100;
                battle_log += "You regained 70 energy! ";
            } else {
                err = 1; 
                battle_log = "You fumbled your input! ";
                continue;
            }
        }

        // 4. Miku decision making logic
        int randomNumber = rand() % 100;
        if (e_currentHealth / 60 < 1) {
            if (randomNumber % 7 == 0 || randomNumber % 5 == 0 || randomNumber % 3 == 0 ) {
                if (e_energy < 40) e_skill = 1;
                else { e_skill = 2; e_energy -= 40; }
            } else if (randomNumber % 8 == 0) { 
                p_attack = 0;
                current_ascii_art = ascii_art2;
                battle_log += "Miku chose to dodge! ";
            } else { e_skill = 3; }
        } else {
            if (randomNumber % 7 == 0 || randomNumber % 6 == 0) {
                if (e_energy < 30) e_skill = 1;
                else { e_skill = 4; e_energy -= 30; }
            } else if (randomNumber % 5 == 0) {
                if (e_energy < 40) e_skill = 1;
                else { e_skill = 2; e_energy -= 40; }
            } else if (randomNumber % 8 == 0) { 
                p_attack = 0;
                current_ascii_art = ascii_art2;
                battle_log += "Miku chose to dodge! ";
            } else { e_skill = 3; }
        }

        // 5. Apply Player damage
        if (p_attack == 1) {
            e_currentHealth -= 30;
            battle_log += "You smashed Miku for 30 damage! ";
            p_attack = 0;
        } else if (p_attack == 2) {
            e_currentHealth -= 20;
            battle_log += "You hit Miku with a delayed setup for 20 damage! ";
            p_attack = 0;
        } else if (p_attack == 3) {
            e_currentHealth -= 65;
            battle_log += "Second hit connects! You dealt 65 damage! ";
            p_attack = 0;
        }
        
        if (e_currentHealth <= 0) { p_win = 1; break; }

        // 6. Apply Mike damage
        if (e_skill == 1) {
            current_ascii_art = ascii_art3;
            battle_log += "Miku regained energy! ";
            e_energy += 70;
            if (100 < e_energy) e_energy = 100;
            e_skill = 0;
        } else if (e_skill == 2) {
            current_ascii_art = ascii_art3;
            battle_log += "Miku regained 60 health! ";
            e_currentHealth += 60;
            if (e_maxHealth < e_currentHealth) e_currentHealth = 180;
            e_skill = 0;
        } else if (e_skill == 3) {
            current_ascii_art = ascii_art5;
            battle_log += "Miku used a basic attack! ";
            if (p_skill == 2) {
                battle_log += "But you DODGED it! ";
                p_skill = 0;
            } else {
                p_currentHealth -= 30;
                battle_log += "You took 30 damage! ";
            }
            e_skill = 0;
        } else if (e_skill == 4) {
            current_ascii_art = ascii_art4;
            battle_log += "Miku used her ULTIMATE ATTACK! ";
            if (p_skill == 2) {
                battle_log += "But you perfectly DODGED it! ";
                p_skill = 0;
            } else {
                p_currentHealth -= 60;
                battle_log += "You took 60 damage! ";
            }
            e_skill = 0;
        }

        if (p_currentHealth <= 0) { e_win = 1; break; }
    }

    system("cls"); // Clear screen for final result

    // Cap healths at 0 so health bar doesn't show negative
    if (e_currentHealth < 0) e_currentHealth = 0;
    if (p_currentHealth < 0) p_currentHealth = 0;

    // Render Final Health Bars
    cout << "Miku\n";
    map<string, string> healthData2 = generateHealthBar(e_currentHealth, e_maxHealth, barWidth);
    cout << healthData2["bar"] << " " << healthData2["percent"] << "%\n";
    
    cout << "Player\n";
    map<string, string> healthData = generateHealthBar(p_currentHealth, p_maxHealth, barWidth);
    cout << healthData["bar"] << " " << healthData["percent"] << "%\n\n";

    // Render Final Battle Log
    cout << "[FINAL LOG] " << battle_log << "\n\n";

    if (p_win)
    {
        cout << art_lost << "\n";
        cout << "\n>>> PLAYER WIN! <<<\n";
    } else {
        cout << art_win << "\n";
        cout << "\n>>> PLAYER LOST! <<<\n";
    }
    
    return 0;
}