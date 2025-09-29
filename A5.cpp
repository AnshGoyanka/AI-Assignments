#include <bits/stdc++.h>
using namespace std;

// Rule structure: IF premises THEN conclusion
struct Rule {
    vector<string> premises;
    string conclusion;
};

bool allPremisesTrue(const vector<string>& premises, const set<string>& facts) {
    for (auto& p : premises) {
        if (facts.find(p) == facts.end())
            return false;
    }
    return true;
}

void forwardChaining(vector<Rule>& rules, set<string>& facts, string goal) {
    bool newFactAdded = true;

    while (newFactAdded) {
        newFactAdded = false;
        for (auto& rule : rules) {
            if (allPremisesTrue(rule.premises, facts) && facts.find(rule.conclusion) == facts.end()) {
                cout << "Applying rule: IF ";
                for (int i = 0; i < rule.premises.size(); i++) {
                    cout << rule.premises[i];
                    if (i < rule.premises.size() - 1) cout << " AND ";
                }
                cout << " THEN " << rule.conclusion << endl;

                facts.insert(rule.conclusion);
                newFactAdded = true;

                if (rule.conclusion == goal) {
                    cout << "\nGoal \"" << goal << "\" has been derived!\n";
                    return;
                }
            }
        }
    }

    cout << "\nNo more facts can be derived.\n";
    if (facts.find(goal) == facts.end()) {
        cout << "Goal \"" << goal << "\" cannot be derived.\n";
    }
}

int main() {
    // Example Knowledge Base
    vector<Rule> rules = {
        {{"A"}, "B"},
        {{"B"}, "C"},
        {{"C", "D"}, "E"},
        {{"E"}, "Goal"}
    };

    // Initial facts
    set<string> facts = {"A", "D"};

    string goal = "Goal";

    cout << "Initial facts: ";
    for (auto& f : facts) cout << f << " ";
    cout << "\n\nForward Chaining Process:\n";

    forwardChaining(rules, facts, goal);

    return 0;
}
