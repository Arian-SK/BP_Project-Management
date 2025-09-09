#include <iostream>
#include <vector>
#include <string>
#include <map>

using namespace std;

// ---------------------- resource class ----------------------
class Resource {
public:
    string name, unit;
    int unit_price;

    Resource(string n = "", string u = "", int p = 0)
        : name(n), unit(u), unit_price(p) {}
};

// ---------------------- worker class ----------------------
class Worker {
public:
    string type, skill;
    int daily_wage;

    Worker(string t = "", string s = "", int w = 0)
        : type(t), skill(s), daily_wage(w) {}
};

// ---------------------- section class ----------------------
class Section {
public:
    string name;
    int duration, days_passed, budget;
    map<string, int> req_resources;
    map<string, int> req_workers;
    map<string, int> assigned_resources;
    map<string, int> assigned_workers;

    Section(string n, int d = 0, int b = 0)
        : name(n), duration(d), budget(b), days_passed(0) {}


    // calculates the completion percentage of the section
    int completion() const {
        if (duration == 0) 
            return 100;
        return (100 * days_passed) / duration;
    }

    // calculates the budget consumed so far based on days passed
    int consumed_budget(const map<string, Worker>& worker_templates) const {
        int cost = 0;
        for (const auto& [worker_type, count] : assigned_workers) {
            auto it = worker_templates.find(worker_type);
            if (it != worker_templates.end()) {
                cost += count * it->second.daily_wage * days_passed;
            }
        }
        return cost;
    }

    // checks if the section has everything it needs to make progress
    bool can_progress(const map<string, Worker>& worker_templates, int days) const {
        // check if all required resources have been assigned
        for (const auto& [res, qty] : req_resources) {
            if (assigned_resources.find(res) == assigned_resources.end() || assigned_resources.at(res) < qty) {
                return false;
            }
        }
        // check if all required workers have been assigned
        for (const auto& [worker_type, count] : req_workers) {
            if (assigned_workers.find(worker_type) == assigned_workers.end() || assigned_workers.at(worker_type) < count) {
                return false;
            }
        }
        // check if there's enough budget for the upcoming days' wages
        int total_wage_for_days = 0;
        for (const auto& [worker_type, count] : assigned_workers) {
            auto it = worker_templates.find(worker_type);
            if (it != worker_templates.end()) {
                total_wage_for_days += count * it->second.daily_wage * days;
            }
        }

        int current_consumed = consumed_budget(worker_templates);
        int remaining_budget_in_section = budget - current_consumed;

        return remaining_budget_in_section >= total_wage_for_days;
    }
};

// ---------------------- project class ----------------------
class Project {
public:
    string name;
    int budget; // unallocated budget
    vector<Section> sections;

    Project(string n, int b = 0)
        : name(n), budget(b) {}

    // adds a new section to this project
    void add_section(const Section& sec) {
        sections.push_back(sec);
    }

    // allocates a portion of the main project budget to a specific section
    void allocate_budget(int amount, int index) {
        if (index >= 0 && index < sections.size() && amount <= budget) {
            sections[index].budget += amount;
            budget -= amount;
        } 
        else {
            cout << "Error: Shomare na motabar ya budje kafi nist.\n";
        }
    }
    
    // calculates the total budget (unallocated + allocated to all sections)
    long long get_total_budget() const {
        long long allocated_budget = 0;
        for(const auto& sec : sections) {
            allocated_budget += sec.budget;
        }
        return this->budget + allocated_budget;
    }
};

// global data
vector<Project> projects; // all projects being managed
map<string, int> inventory; // available resources in the warehouse
map<string, int> available_workers; // available hired workers
map<string, Resource> resource_templates; // definitions of all possible resources
map<string, Worker> worker_templates; // definitions of all possible worker types


// ---------------------- menu functions ----------------------

void print_menu() {
    cout << "\n=========== MENU ASLI ===========\n";
    cout << "--- Sakht Proje va Bakhsh ---\n";
    cout << "1. Tarif Proje Jadid\n";
    cout << "2. Tarif Bakhsh Jadid Baraye Proje\n";
    cout << "--- Tarif Manabe va Nirou ---\n";
    cout << "3. Tarif Noe Manba Jadid\n";
    cout << "4. Tarif Noe Nirou Jadid\n";
    cout << "--- Barname Rizi Proje ---\n";
    cout << "5. Tain Niazmandi haye Bakhsh\n";
    cout << "--- Tadarokat va Estekhdam ---\n";
    cout << "6. Kharid Manabe (be anbar)\n";
    cout << "7. Estekhdam Nirou\n";
    cout << "--- Ejraye Proje ---\n";
    cout << "8. Takhsis Manba/Nirou be Bakhsh\n";
    cout << "9. Takhsis Boodjeh be Bakhsh\n";
    cout << "10. Afzayesh Boodjeh Koll Proje\n";
    cout << "--- Shabeh Sazi va Gozaresh ---\n";
    cout << "11. Gozar Zaman\n";
    cout << "12. Namayesh List Projeha\n";
    cout << "13. Gozaresh Kamel Vaziat\n";
    cout << "14. Khorooj\n";
    cout << "===============================\n";
}

void add_project() {
    string name;
    int budget;
    cout << "Nam-e proje ra vared konid: ";
    cin >> ws;
    getline(cin, name);
    cout << "Mizan boodjeh koll ra vared konid: ";
    cin >> budget;
    projects.emplace_back(name, budget);
    cout << "Proje ba movafaghiat ezafe shod.\n";
}

void add_section_to_project() {
    if (projects.empty()) {
        cout << "Hich projei sabt nashode ast. Lotfan avval proje tarif konid.\n";
        return;
    }

    string name;
    int duration;
    cout << "Nam-e bakhsh ra vared konid: ";
    cin >> ws;
    getline(cin, name);
    cout << "Moddat zaman (be rooz): ";
    cin >> duration;

    cout << "List-e projh-ha:\n";
    for (int i = 0; i < projects.size(); ++i) {
        cout << i << ". " << projects[i].name << "\n";
    }

    int index;
    cout << "Shomare-ye proje mored nazar ra vared konid: ";
    cin >> index;

    if (index < 0 || index >= projects.size()) {
        cout << "Shomare-ye na motabar.\n";
        return;
    }

    Section sec(name, duration, 0); // starts with 0 budget
    projects[index].add_section(sec);
    cout << "Bakhsh be projhe ezafe shod.\n";
}

void add_resource_template() {
    string name, unit;
    int unit_price;
    cout << "Nam-e manba jadid (mesl: siman): ";
    cin >> ws;
    getline(cin, name);
    cout << "Vahed andazegiri (mesl: kg): ";
    cin >> unit;
    cout << "Gheymat har vahed: ";
    cin >> unit_price;

    resource_templates[name] = Resource(name, unit, unit_price);
    inventory[name] = 0; // starts with 0 in inventory
    cout << "Noe manba jadid ba movafaghiat tarif shod.\n";
}

void add_worker_template() {
    string type, skill;
    int daily_wage;
    cout << "Noe nirou jadid (mesl: mohandes, kargar): ";
    cin >> ws; 
    getline(cin, type);
    cout << "Takhasos (mesl: sakhteman, bargh): ";
    cin >> skill;
    cout << "Dastmozd roozane: ";
    cin >> daily_wage;
    
    worker_templates[type] = Worker(type, skill, daily_wage);
    available_workers[type] = 0; // starts with 0 available
    cout << "Noe nirou jadid ba movafaghiat tarif shod.\n";
}

void set_section_requirements() {
    if (projects.empty()) {
        cout << "Hich proje-i sabt nashode ast.\n";
        return;
    }

    cout << "Proje mored nazar ra entekhab konid:\n";
    for (int i = 0; i < projects.size(); ++i)
        cout << i << ". " << projects[i].name << "\n";

    int proj_index;
    cout << "Shomare proje: ";
    cin >> proj_index;
    if (proj_index < 0 || proj_index >= projects.size()) {
        cout << "Shomare na motabar.\n";
        return;
    }

    auto& proj = projects[proj_index];
    if (proj.sections.empty()) {
        cout << "In proje hich bakhshi nadarad.\n";
        return;
    }

    cout << "Bakhsh mored nazar ra entekhab konid:\n";
    for (int i = 0; i < proj.sections.size(); ++i)
        cout << i << ". " << proj.sections[i].name << "\n";

    int sec_index;
    cout << "Shomare bakhsh: ";
    cin >> sec_index;
    if (sec_index < 0 || sec_index >= proj.sections.size()) {
        cout << "Shomare na motabar.\n";
        return;
    }

    int choice;
    cout << "Noe niazmandi? (0: Manba, 1: Nirou): ";
    cin >> choice;
    
    string item_name;
    int count;

    if (choice == 0) { // Resource
        cout << "Nam manba: ";
        cin >> ws; 
        getline(cin, item_name);
        cout << "Tedad mored niaz: ";
        cin >> count;

        if (resource_templates.find(item_name) == resource_templates.end()) {
            cout << "In noe manba tarif nashode. Lotfan avval anra tarif konid.\n";
            return;
        }
        proj.sections[sec_index].req_resources[item_name] = count;
    } 
    else if (choice == 1) { // Worker
        cout << "Noe nirou: ";
        cin >> ws; 
        getline(cin, item_name);
        cout << "Tedad mored niaz: ";
        cin >> count;
        
        if (worker_templates.find(item_name) == worker_templates.end()) {
            cout << "In noe nirou tarif nashode. Lotfan avval anra tarif konid.\n";
            return;
        }
        proj.sections[sec_index].req_workers[item_name] = count;
    } 
    else {
        cout << "Entekhab na motabar.\n";
        return;
    }
    cout << "Niazmandi ba movafaghiat sabt shod.\n";
}

void buy_resource() {
    if (resource_templates.empty()) {
        cout << "Hich noe manbayi tarif nashode. Lotfan avval yek noe manba tarif konid.\n";
        return;
    }
    
    cout << "List-e manabe mojood dar anbar:\n";
    for(const auto& [name, res] : resource_templates) {
        cout << "- " << name << " (Mojoodi: " << inventory[name] << ")\n";
    }

    string name;
    int count;
    cout << "Nam-e manba-i ke mikhaid bekharid: ";
    cin >> ws; 
    getline(cin, name);
    if (resource_templates.find(name) == resource_templates.end()) {
        cout << "In manba tarif nashode.\n";
        return;
    }
    cout << "Meghdar kharid: ";
    cin >> count;

    int total_cost = count * resource_templates[name].unit_price;

    cout << "Az boodjeh kodam proje baraye in kharid estefade shavad?\n";
    for (int i = 0; i < projects.size(); ++i)
        cout << i << ". " << projects[i].name << " (Boodjeh Takhsis Nayafte: " << projects[i].budget << ")\n";

    int proj_index;
    cout << "Shomare proje: ";
    cin >> proj_index;
    if (proj_index < 0 || proj_index >= projects.size()) {
        cout << "Shomare na motabar.\n";
        return;
    }

    if (projects[proj_index].budget < total_cost) {
        cout << "Boodjeh takhsis nayafte proje baraye in kharid kafi nist.\n";
        return;
    }

    projects[proj_index].budget -= total_cost;
    inventory[name] += count;
    cout << "Kharid ba movafaghiat anjam shod. Manabe be anbar ezafe shod.\n";
}

void hire_worker() {
    if (worker_templates.empty()) {
        cout << "Hich noe nirouyi tarif nashode. Lotfan avval yek noe nirou tarif konid.\n";
        return;
    }
    cout << "List-e anvae nirou:\n";
    for(const auto& [type, worker] : worker_templates) {
        cout << "- Noe: " << type << " (Tedad mojood: " << available_workers[type] << ")\n";
    }

    string type;
    int count;
    cout << "Noe nirouyi ke mikhaid estekhdam konid: ";
    cin >> ws; getline(cin, type);
    if (worker_templates.find(type) == worker_templates.end()) {
        cout << "In noe nirou tarif nashode.\n";
        return;
    }
    cout << "Tedad: ";
    cin >> count;

    available_workers[type] += count;
    cout << count << " nafar " << type << " estekhdam shodand va amade be kar hastand.\n";
}

void assign_to_section() {
    if (projects.empty()) {
        cout << "Hich proje-i vojud nadarad.\n";
        return;
    }

    cout << "Proje mored nazar ra entekhab konid:\n";
    for (int i = 0; i < projects.size(); ++i)
        cout << i << ". " << projects[i].name << "\n";

    int proj_index;
    cout << "Shomare proje: ";
    cin >> proj_index;
    if (proj_index < 0 || proj_index >= projects.size()) {
        cout << "Entekhab na motabar.\n";
        return;
    }

    auto& proj = projects[proj_index];
    if (proj.sections.empty()) {
        cout << "In proje hich bakhshi nadarad.\n";
        return;
    }

    cout << "Bakhsh mored nazar ra entekhab konid:\n";
    for (int i = 0; i < proj.sections.size(); ++i)
        cout << i << ". " << proj.sections[i].name << "\n";

    int sec_index;
    cout << "Shomare bakhsh: ";
    cin >> sec_index;
    if (sec_index < 0 || sec_index >= proj.sections.size()) {
        cout << "Entekhab na motabar.\n";
        return;
    }

    int choice;
    cout << "Mikhahid chi takhsis dahid? (0: Manba, 1: Nirou): ";
    cin >> choice;

    string item_name;
    int count;

    if (choice == 0) { // Resource
        cout << "Nam manba: ";
        cin >> ws; 
        getline(cin, item_name);
        cout << "Tedad baraye takhsis: ";
        cin >> count;

        if (inventory.find(item_name) == inventory.end() || inventory[item_name] < count) {
            cout << "Manba dar anbar be tedad kafi mojood nist.\n";
            return;
        }

        proj.sections[sec_index].assigned_resources[item_name] += count;
        inventory[item_name] -= count;
        cout << "Manba ba movafaghiat takhsis yaft.\n";
    } 
    else if (choice == 1) { // Worker
        cout << "Noe nirou: ";
        cin >> ws; 
        getline(cin, item_name);
        cout << "Tedad baraye takhsis: ";
        cin >> count;

        if (available_workers.find(item_name) == available_workers.end() || available_workers[item_name] < count) {
            cout << "Nirou amade be kar be tedad kafi mojood nist.\n";
            return;
        }

        proj.sections[sec_index].assigned_workers[item_name] += count;
        available_workers[item_name] -= count;
        cout << "Nirou ba movafaghiat takhsis yaft.\n";
    } 
    else {
        cout << "Entekhab na motabar.\n";
    }
}

void allocate_budget_to_section() {
    if (projects.empty()) {
        cout << "Hich proje-i vojud nadarad.\n";
        return;
    }

    cout << "Proje ra entekhab konid:\n";
    for (int i = 0; i < projects.size(); ++i)
        cout << i << ". " << projects[i].name << " (Boodjeh Takhsis Nayafte: " << projects[i].budget << ")\n";

    int proj_index;
    cout << "Shomare proje: ";
    cin >> proj_index;
    if (proj_index < 0 || proj_index >= projects.size()) {
        cout << "Shomare na motabar.\n";
        return;
    }

    auto& proj = projects[proj_index];
    if (proj.sections.empty()) {
        cout << "In proje hich bakhshi nadarad.\n";
        return;
    }

    cout << "Bakhsh ra entekhab konid:\n";
    for (int i = 0; i < proj.sections.size(); ++i)
        cout << i << ". " << proj.sections[i].name << "\n";

    int sec_index;
    cout << "Shomare bakhsh: ";
    cin >> sec_index;
    if (sec_index < 0 || sec_index >= proj.sections.size()) {
        cout << "Shomare na motabar.\n";
        return;
    }

    int amount;
    cout << "Meghdar boodjeh baraye takhsis az proje be in bakhsh: ";
    cin >> amount;
    
    if (amount > proj.budget) {
        cout << "Boodjeh takhsis nayafte proje kafi nist. Bishtar az " << proj.budget << " nemitavan takhsis dad.\n";
    } 
    else if (amount > 0) {
        proj.allocate_budget(amount, sec_index);
        cout << "Boodjeh be bakhsh movared nazar takhsis yaft.\n";
    } 
    else {
        cout << "Meghdar na motabar.\n";
    }
}

void add_project_budget() {
    if (projects.empty()) {
        cout << "Hich proje-i vojud nadarad.\n";
        return;
    }

    cout << "Be kodam proje mikhahid boodjeh ezafe konid?\n";
    for (int i = 0; i < projects.size(); ++i)
        cout << i << ". " << projects[i].name << "\n";

    int proj_index;
    cout << "Shomare proje: ";
    cin >> proj_index;
    if (proj_index < 0 || proj_index >= projects.size()) {
        cout << "Shomare na motabar.\n";
        return;
    }

    int amount;
    cout << "Meghdar boodjeh ezafi (be boodjeh koll ezafe mishavad): ";
    cin >> amount;
    if(amount > 0) {
        projects[proj_index].budget += amount;
        cout << "Boodjeh ba movafaghiat ezafe shod.\n";
    } 
    else {
        cout << "Meghdar na motabar.\n";
    }
}

void simulate_time(int days) {
    if (days <= 0) 
        return;
    for (auto& proj : projects) {
        for (auto& sec : proj.sections) {
            if (sec.completion() == 100) 
                continue; // skip completed sections

            if (sec.can_progress(worker_templates, days)) {
                cout << "Bakhsh '" << sec.name << "' az proje '" << proj.name << "' dar hale pishraft ast.\n";
                sec.days_passed += days;
                if (sec.days_passed > sec.duration) {
                    sec.days_passed = sec.duration;
                }
            } 
            else {
                cout << "Emkan pishraft bakhsh '" << sec.name << "' az proje '" << proj.name << "' vojud nadarad.\n";
                cout << "  Dalil: Pishniazha takmil nist ya boodjeh baraye hoghoogh kafi nist.\n";
            }
        }
    }
    cout << "Zaman be andazeye " << days << " rooz gozasht.\n";
}

void show_projects() {
    if (projects.empty()) {
        cout << "Hich projhe-i baraye namayesh vojud nadarad.\n";
        return;
    }

    for (int i = 0; i < projects.size(); ++i) {
        cout << i + 1 << ". Proje: " << projects[i].name 
             << " | Boodjeh Koll: " << projects[i].get_total_budget()
             << " | Boodjeh Takhsis Nayafte: " << projects[i].budget << "\n";
             
        if (projects[i].sections.empty()) {
            cout << "   - In proje hanooz bakhshi nadarad.\n";
        } 
        else {
            for (int j = 0; j < projects[i].sections.size(); ++j) {
                const auto& sec = projects[i].sections[j];
                cout << "   - Bakhsh: " << sec.name
                     << " | Moddat: " << sec.duration
                     << " | Darsad Takmil: " << sec.completion() << "%"
                     << " | Boodjeh Bakhsh: " << sec.budget << "\n";
            }
        }
    }
}

void report_status() {
    cout << "\n===== GOZARESH VAZIAT =====\n";

    cout << "\n>> VAZIAT ANBAR VA NIROOHA:\n";
    cout << "Manabe Mojood dar Anbar:\n";
    if (inventory.empty()) 
        cout << "  Anbar khali ast.\n";
    for (const auto& [name, qty] : inventory) {
        if(resource_templates.count(name))
            cout << "  - " << name << ": " << qty << " " << resource_templates[name].unit << "\n";
    }

    cout << "Niroohaye Amade be Kar (Bikar):\n";
    if (available_workers.empty()) 
        cout << "  Hich nirouyi amade be kar nist.\n";
    for (const auto& [type, count] : available_workers) {
        cout << "  - Noe: " << type << " (" << worker_templates[type].skill << "): " << count << " nafar\n";
    }

    cout << "\n>> VAZIAT PROJEHA:\n";
    if (projects.empty()) {
        cout << "Hich proje-i baraye gozaresh vojud nadarad.\n";
        return;
    }
    for (auto& proj : projects) {
        cout << "--------------------------------------------------\n";
        cout << "Proje: " << proj.name 
             << " | Boodjeh Koll: " << proj.get_total_budget()
             << " | Boodjeh Takhsis Nayafte: " << proj.budget << "\n";
        cout << "--------------------------------------------------\n";

        if(proj.sections.empty()) {
            cout << "  In proje hich bakhshi nadarad.\n\n";
            continue;
        }

        for (auto& sec : proj.sections) {
            int consumed = sec.consumed_budget(worker_templates);
            int remaining_budget = sec.budget - consumed;

            cout << "  Bakhsh: " << sec.name << " (" << sec.completion() << "% pishraft)\n";
            cout << "  - Moddat: " << sec.days_passed << "/" << sec.duration << " rooz\n";
            cout << "  - Boodjeh: " << sec.budget << " | Masraf Shode: " << consumed << " | Mande: " << remaining_budget << "\n";
            
            cout << "  - Niazmandi Manabe (Tamin Shode/Koll):\n";
            if (sec.req_resources.empty()) {
                cout << "    Niazmandi tarif nashode.\n";
            } 
            else {
                for(const auto& [name, required_qty] : sec.req_resources) {
                    int assigned_qty;
                    if (sec.assigned_resources.count(name) > 0) {
                        assigned_qty = sec.assigned_resources.at(name);
                    } 
                    else {
                        assigned_qty = 0;
                    }
                    cout << "    * " << name << ": " << assigned_qty << "/" << required_qty << " tamin shode.\n";
                }
            }

            cout << "  - Niazmandi Nirou (Tamin Shode/Koll):\n";
            if (sec.req_workers.empty()) {
                cout << "    Niazmandi tarif nashode.\n";
            } 
            else {
                for(const auto& [type, required_count] : sec.req_workers) {
                    int assigned_count;
                    if (sec.assigned_workers.count(type) > 0) {
                        assigned_count = sec.assigned_workers.at(type);
                    } 
                    else {
                        assigned_count = 0;
                    }
                    cout << "    * Noe: " << type << " (" << worker_templates[type].skill << "): " << assigned_count << "/" << required_count << " tamin shode.\n";
                }
            }
            cout << "\n";
        }
    }
}

void exit_program() {
    cout << "Khorooj az barname...\n";
    exit(0);
}

int main() {
    while (true) {
        print_menu();
        cout << "Entekhab shoma: ";
        
        string input;
        cin >> input;

        bool is_number = true;
        for (int i = 0; i < input.size(); i++) {
            if (!isdigit(input[i])) {
                is_number = false;
                break;
            }
        }

        if (is_number == false) {
            cout << "Lotfan faghat adad vared konid.\n";
            continue;
        }

        int choice = stoi(input);

        switch (choice) {
            case 1: 
                add_project(); 
                break;
            case 2: 
                add_section_to_project(); 
                break;
            case 3: 
                add_resource_template(); 
                break;
            case 4: 
                add_worker_template(); 
                break;
            case 5: 
                set_section_requirements(); 
                break;
            case 6: 
                buy_resource(); 
                break;
            case 7: 
                hire_worker(); 
                break;
            case 8: 
                assign_to_section(); 
                break;
            case 9: 
                allocate_budget_to_section(); 
                break;
            case 10: 
                add_project_budget(); 
                break;
            case 11: {
                int days;
                cout << "Tedad rooz baraye shabeh sazi: ";
                cin >> days;
                simulate_time(days);
                break;
            }
            case 12: 
                show_projects(); 
                break;
            case 13: 
                report_status(); 
                break;
            case 14: 
                exit_program(); 
                break;
            default: 
            cout << "Entekhab eshtebah ast, dobare talash konid.\n";
        }
    }
    return 0;
}