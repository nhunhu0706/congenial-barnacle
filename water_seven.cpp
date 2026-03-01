#include "water_seven.h"

////////////////////////////////////////////////////////////////////////
/// STUDENT'S ANSWER BEGINS HERE
/// Complete the following functions
/// DO NOT modify any parameters in the functions.
////////////////////////////////////////////////////////////////////////
//Task 0
bool readInput(
    const string &filename,
    char character[FIXED_CHARACTER][MAX_NAME], int hp[FIXED_CHARACTER], 
    int skill[FIXED_CHARACTER], int &shipHP, int &repairCost){
        ifstream file(filename);
    if (!file.is_open()) return false;

    string line;
    int index = 0; 

    while (getline(file, line))
    {
        if (line.empty()) continue;

        stringstream ss(line);
        string name;
        int tempHP, tempSkill;
        
        ss >> name; 

        if (name == "GOING_MERRY") {
        ss >> shipHP >> repairCost;
        if (shipHP < 0) shipHP = 0; else if (shipHP > 1000) shipHP = 1000;
        if (repairCost < 0) repairCost = 0; else if (repairCost > 3000) repairCost = 3000;
        } else {
        ss >> tempHP >> tempSkill;
        if (tempHP < 0) tempHP = 0; else if (tempHP > 1000) tempHP = 1000;
        if (tempSkill < 0) tempSkill = 0; else if (tempSkill > 100) tempSkill = 100;

            bool found = false;
            for (int i = 0; i < index; i++) {
                if (strcmp(character[i], name.c_str()) == 0) {
                    hp[i] = tempHP;
                    skill[i] = tempSkill;
                    found = true;
                    break;
                }
            }
            if (!found && index < FIXED_CHARACTER) {
                strcpy(character[index], name.c_str());
                hp[index] = tempHP;
                skill[index] = tempSkill;
                index++;
            }
        }
    }
    file.close();
    return true;
}



// Task 1
int damageEvaluation(int shipHP, int repairCost){
    int cnt = 0;
    if (shipHP >= 455) return repairCost;
    else {
        int shipHP_copy = shipHP;
        int shipHP_digit_sum = 0;
        while (shipHP_copy >0   ) {
            shipHP_digit_sum += shipHP_copy % 10;
            shipHP_copy /= 10;
        }
        for (int i = 1; i <= shipHP_digit_sum/2; i++) {
            if (shipHP_digit_sum % i == 0) {
                cnt += i;
        }
    }
        if (cnt == shipHP_digit_sum && shipHP_digit_sum > 0) return (int)ceil(repairCost * 1.5);
        else return repairCost;
    }
}


// Task 2
int conflictSimulation(
    char character[FIXED_CHARACTER][MAX_NAME], int hp[FIXED_CHARACTER], int skill[FIXED_CHARACTER],
    int shipHP, int repairCost){
        int skillLuffy = 0;
        int skillUsopp = 0;
        for (int i = 0; i < FIXED_CHARACTER; i++) {
            if (strcmp(character[i], "LUFFY") == 0){
                skillLuffy = skill[i];
            }
            if (strcmp(character[i], "USOPP") == 0){
                skillUsopp = skill[i];
        }
        }
        int conflictIndex = (skillLuffy -skillUsopp) + ceil(double(repairCost) / 100.0) + ceil(double(500-shipHP)/50.0);
        int cnt = 0;
        while (cnt <10 && conflictIndex < 255) {
        switch (conflictIndex%6){
            case 0:
                conflictIndex +=255;
                break;
            case 1:
                conflictIndex += 20;
                break;
            case 2:
                conflictIndex += 50;
                break;
            case 3:
                conflictIndex += 70;
                break;
            case 4:
                conflictIndex += 90;
                break;
            case 5:
                conflictIndex += 100;
                break;
        }
        cnt++;
    }
        return conflictIndex;
    }

// Task 3
void resolveDuel(
    char character[FIXED_CHARACTER][MAX_NAME], int hp[FIXED_CHARACTER], int skill[FIXED_CHARACTER],
    int conflictIndex, int repairCost, char duel[FIXED_CHARACTER][MAX_NAME]){
        int skillLuffy = 0;
        int skillUsopp = 0;
        int memskill[FIXED_CHARACTER-2];
        char memname[FIXED_CHARACTER-2][MAX_NAME];
        int cost[FIXED_CHARACTER-2];
        int index = 0;
        for (int i = 0; i < FIXED_CHARACTER; i++) {
            if (strcmp(character[i], "LUFFY") == 0) {
                skillLuffy = skill[i];
            }
            else if (strcmp(character[i], "USOPP") == 0) {
                skillUsopp = skill[i];
            }
            else {
                strcpy(memname[index], character[i]);
                memskill[index] = skill[i];
                cost[index] = hp[i]%10 +1;
                index++;
            }
    }
    int U = skillUsopp + (int)ceil(conflictIndex / 20.0) + (int)ceil(repairCost / 500.0);
    int minCost = INT_MAX;
    int minCount = INT_MAX;
    int bestCombination = 0;
    for (int i = 0; i < pow(2, index); i++) {
        int totalCost = skillLuffy;
        for (int j = 0; j < index; j++) {
            if (i & (1 << j)) {
                totalCost += memskill[j];
            }
        }
        if (totalCost >= U) {
            int costSum = 0;
            int count = 0;
            for (int j = 0; j < index; j++) {
                if (i & (1 << j)) {
                    costSum += cost[j];
                    count++;
                }
            }
            if (costSum < minCost) {
                minCost = costSum;
                minCount = count;
                bestCombination = i;
        }
            else if (costSum == minCost && count < minCount) {
                minCount = count;
                bestCombination = i;
            }
        }
    }
    if (minCost != INT_MAX) {
        int duelIndex = 0;
        for (int j = 0; j < index; j++) {
            if (bestCombination & (1 << j)) {
                strcpy(duel[duelIndex], memname[j]);
                duelIndex++;
            }
        }
    }
}

// Task 4
void decodeCP9Message(char character[FIXED_CHARACTER][MAX_NAME], 
    int hp[FIXED_CHARACTER], int skill[FIXED_CHARACTER], int conflictIndex, 
    int repairCost, char cipherText[], char resultText[]){
        int key = (conflictIndex + repairCost) % 26;
        int B = (key % 5) + 4;
        int checksum = 0;
        int sindex = 0;
        for (int i = 0; i < strlen(cipherText); i++) {
            if (cipherText[i] == '#') {
                sindex = i;
                break;
            }
            else {
                checksum += cipherText[i];
            }
        }
        checksum = checksum % 100;
        int checker = (cipherText[sindex+1] - '0') * 10 + (cipherText[sindex+2] - '0');
        if (checker != checksum) {
            resultText[0] = '\0';
            return;
        }
        else {

            for (int i = 0; i < sindex; i+=B) {
                int end = (i + B < sindex) ? i + B -1 : sindex -1;
                int start = i;
                while (end >= i) {
                    resultText[start] = cipherText[end];
                    start++;
                    end--;
                }
            }
                resultText[sindex] = '\0';
        }
        for (int i=0; i < strlen(resultText); i++) {
            if (resultText[i] >= 'a' && resultText[i] <= 'z') {
                resultText[i] = (26 + resultText[i] - 'a' - key) % 26 + 'a';
            }
            else if (resultText[i] >= 'A' && resultText[i] <= 'Z') {
                resultText[i] = (26 + resultText[i] - 'A' - key) % 26 + 'A';
            }
            else if (resultText[i] >= '0' && resultText[i] <= '9') {
                resultText[i] = (10 + resultText[i] - '0' - key % 10) % 10 + '0';
            }

        }
        string plaintext = resultText;
        if (plaintext.find("CP9") != string::npos && plaintext.find("ENIESLOBBY") != string::npos) {
            plaintext += "_TRUE";
        }
        else {
            plaintext += "_FALSE";
        }
        strcpy(resultText, plaintext.c_str());
    }
// Task 5
int analyzeDangerLimit(int grid[MAX_GRID][MAX_GRID], int rows, int cols) {
    int maxRowSum = 0;
    int maxCell = 0;
    for (int i = 0; i < rows; i++) {
        int rowSum = 0;
        for (int j = 0; j < cols; j++) {
            if (grid[i][j] >= 0) {
                rowSum += grid[i][j];
            }
            if (grid[i][j] > maxCell) {
                maxCell = grid[i][j];
            }
        }
        if (rowSum > maxRowSum) {
            maxRowSum = rowSum;
        }
    }
    int dangerLimit = maxRowSum + maxCell;
    return dangerLimit;
}


bool evaluateRoute(int grid[MAX_GRID][MAX_GRID], int rows, int cols, int dangerLimit){
    int currentDanger = 0;
    const int INF = 1e9;
    int dp[MAX_GRID][MAX_GRID];
    if (grid[0][0] < 0) {
        return false;
    }
    else {
        dp[0][0] = grid[0][0];
    }
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (i == 0 && j == 0) continue;
            if (grid[i][j] < 0) {
                dp[i][j] = INF;
            }
            else {
                int up = (i > 0) ? dp[i-1][j] : INF;
                int left = (j > 0) ? dp[i][j-1] : INF;
                dp[i][j] = grid[i][j] + min(up, left);
            }
        }
    }
    currentDanger = dp[rows-1][cols-1];
    return currentDanger <= dangerLimit;
}


////////////////////////////////////////////////
/// END OF STUDENT'S ANSWER
////////////////////////////////////////////////
