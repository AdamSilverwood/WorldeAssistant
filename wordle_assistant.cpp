#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <sstream>

/// auxiliary function for printing
std::string domains_to_str(const std::vector<std::string>& domains){
    std::stringstream out;
    for(const auto& domain : domains){
        out << domain << "\n";
    }
    return out.str();
}
 
/// auxiliary function for printing
/// please note that the argument is std::map and not std::unordered_map
std::string must_be_present_to_str(const std::map<char, int>& mbp){
    std::stringstream out;
    out << "{ ";
    for(const auto& mbp_pair : mbp){
        out << "<" << mbp_pair.first << ": " << mbp_pair.second << "> ";
    }
    out << "}";
    out << "\n";
    return out.str();
}

class WordleAssistant{

public:

    WordleAssistant(int word_length) : word_length(word_length){

        for (int i = 0; i < word_length; i++){
            domains.push_back("abcdefghijklmnopqrstuvwxyz");
        }
    }

    std::vector<std::string> get_domains() const{
        return domains;
    }

    std::map<char, int> get_must_be_present() const{
        return must_be_present;
    }

    void load_attempt(const std::pair<std::string, std::string>& attempt){

        std::string alphabet;
        alphabet = "abcdefghijklmnopqrstuvwxyz";

        std::vector<char> v;

        for (int i = 0; i < word_length; i++){
            v.push_back('#');
        }

        if (attempt.second.size() < word_length){
            return; //This is to avoid a segmentaion fault in the case that the word size doesn't match the input
        }

        for (int i = 0; i < 26; i++){
            std::map<char, int> current_occurance;

            char letter = alphabet[i];

            yellow = false;
            green = false;

            for (int j = 0; j < word_length; j++){
                
                if (attempt.first[j] == letter){

                    if (attempt.second[j] == '#'){
                        grey_found[letter] = j;
                        if (yellow){
                            for (int x = 0; x < 26; x++){
                                if (domains[j][x] == letter){
                                    domains[j][x] = '#';
                                }
                            }
                        }
                        if (green && !yellow){
                            for (int y = 0; y < word_length; y++){
                                for (int x = 0; x < 26; x++){
                                    if (domains[y][x] == letter && v[y] != letter){
                                        domains[y][x] = '#';
                                    }
                                }
                            }
                        }
                        else if (!green && !yellow) {
                            for (int y = 0; y < word_length; y++){
                                for (int x = 0; x < 26; x++){
                                    if (domains[y][x] == letter){ //Standard function for replacement
                                        domains[y][x] = '#';
                                    }
                                }
                            }
                        }
                    }

                    else if (attempt.second[j] == '+'){
                        current_occurance[letter] += 1;
                        yellow_found[letter] = j;
                        for (int x = 0; x < 26; x++){
                            if (domains[j][x] == letter){
                                domains[j][x] = '#';
                                yellow = true; //In Wordle, yellow letters always comes before grey letters, regardless of positon, for repeated characters
                            }
                        }
                    }

                    else if (attempt.second[j] == '='){
                        current_occurance[letter] += 1;
                        v[j] = letter;
                        domains[j][i] = letter;
                        for (int x = 0; x < 26; x++){
                            if (domains[j][x] != letter){
                                domains[j][x] = '#';
                                green = true;
                            }
                        }
                    }
                }
            }

            if (current_occurance.find(letter) != current_occurance.end() && current_occurance[letter] > maximum_occurance[letter]){
                maximum_occurance[letter] = current_occurance[letter];
                must_be_present = maximum_occurance;
            }

            green_found = v;
        }
    }

    bool compatible_with_attempts(const std::string& word) const{

        bool condition = false;

        if (word.size() != word_length){ //Test for appropriate word-length
            return false;
        }

        for (int i = 0; i < word.size(); i++){ //Test for grey
            if (grey_found.find(word[i]) != grey_found.end()){
                if (yellow_found.find(word[i]) != yellow_found.end()){
                    condition = true;
                    for (int j = 0; j < word.size(); j++){
                        auto it = grey_found.find(word[j]); 
                        if (it != grey_found.end()){ 
                            if (it->second == j){
                                return false;
                            }
                        }
                    }
                }
                else {
                    bool test = false;
                    for (int j = 0; j < green_found.size(); j++){
                        if (green_found[j] == word[i]){
                            condition = true;
                            test = true;
                        }
                    }
                    if (!test){
                        return false;
                    }
                }
            }
        }

        for (int i = 0; i < word.size(); i++){ //Test for yellow
            auto it = yellow_found.find(word[i]); 
            if (it != yellow_found.end()){ 
                if (it->second == i){
                    return false;
                }
            }
        }

        for (int i = 0; i < green_found.size(); i++){ //Test for green
            if (green_found[i] != '#'){
                if (green_found[i] != word[i]){
                    return false;
                }
            }
        }

        std::map<char, int> current_occurance;

        for (char letter : word){
            current_occurance[letter]++;
        }
        
        for (const auto& [key, value] : must_be_present){ //Test for required inputs
            if (condition){
                if (current_occurance[key] != value){
                    return false;
                }
            }
            else {
                if (current_occurance[key] < value){
                    return false;
                }
            }
        }

        return true;
    }

private:

    int word_length;

    std::vector<std::string> domains;

    std::map<char, int> must_be_present;

    std::map<char, int> maximum_occurance;

    std::map<char, int> grey_found;

    std::map<char, int> yellow_found;

    std::vector<char> green_found;

    bool yellow;

    bool green;

    //If a letter found is found in 2 or more of a category priority green > yellow > grey

};
 
int main(){
 
    /// constructor with the length of the word for this instance of the game
 
    WordleAssistant wa1(5);
 
    std::cout << domains_to_str(wa1.get_domains()) << std::endl;
    std::cout << must_be_present_to_str(wa1.get_must_be_present()) << std::endl;

    /// preparing input for function load_attempt 
    /// including a word and feedback for that word
    /// the idea is that we played this word and we got this feedback from Wordle or similar
 
    /// I am using on purpose strings that are not actual words in English
    /// (the official Wordle wouldn't let us attempt this as a guess)
    /// to emphasise that we are not concerned with that aspect
    /// as we may be playing a version of Wordle for a different language
    /// or a different dictionary set
 
    /// in the feedback we use these symbols:
    /// # is like grey in Wordle
    /// + is like yellow in Wordle
    /// = is like green in Wordle
 
    std::pair<std::string, std::string> attempt;
    attempt.first = "azyfb";
    attempt.second = "#=++#";
 
    wa1.load_attempt(attempt);
 
    /// consider the log of the printing included below to see how the information has changed
    std::cout << domains_to_str(wa1.get_domains()) << std::endl;
 
    /// function get_must_be_present() must return std::map<char, int>
    /// not std::unordered_map<char, int>
    std::cout << must_be_present_to_str(wa1.get_must_be_present()) << std::endl;
    //std::cout << "{ <f: 1> <y: 1> <z: 1> }" << " expected" << std::endl;
 
    /// a few examples of using the information in order to assess whether
    /// a certain word is compatible with the information we have so far 
    /// this function must return a bool
    /// which will usually be printed as 1 or 0 as we know
    std::cout << wa1.compatible_with_attempts("fzfyx") << std::endl;
    std::cout << wa1.compatible_with_attempts("azyfb") << std::endl;
    std::cout << wa1.compatible_with_attempts("czfcy") << std::endl;
    std::cout << wa1.compatible_with_attempts("fzfcc") << std::endl;

    std::cout << wa1.compatible_with_attempts("czfyc") << std::endl; //Test grey
    std::cout << wa1.compatible_with_attempts("azfyb") << std::endl; //Test grey
    std::cout << wa1.compatible_with_attempts("ccfyz") << std::endl; //Test green
    std::cout << wa1.compatible_with_attempts("czyfc") << std::endl; //Test yellow
 
    /// we can also directly write like this, no need for an auxiliary std::pair
    wa1.load_attempt({"cccff", "###++"});
 
    std::cout << domains_to_str(wa1.get_domains()) << std::endl;
    std::cout << must_be_present_to_str(wa1.get_must_be_present()) << std::endl;
    //std::cout << "{ <f: 2> <y: 1> <z: 1> }" << " expected" << std::endl;
 
    /// in this case the Wordle-equivalent with which we are playing 
    /// has told us that the word is the correct guess
    wa1.load_attempt({"fzfyx", "====="});
 
    /// we see how the update in information reflects this
    std::cout << domains_to_str(wa1.get_domains()) << std::endl;
    std::cout << must_be_present_to_str(wa1.get_must_be_present()) << std::endl;
    //std::cout << "{ <f: 2> <x: 1> <y: 1> <z: 1> }" << " expected" << std::endl;
 
    /// another instance this time with word of length 3
    WordleAssistant wa2(3);
 
    wa2.load_attempt({"aaa", "###"});
    wa2.load_attempt({"cde", "##+"}); //Error found here
    /// of course we should be able to also load more than one attempt
    /// before accessing information 
 
    std::cout << domains_to_str(wa2.get_domains()) << std::endl;
    std::cout << must_be_present_to_str(wa2.get_must_be_present()) << std::endl;
    //std::cout << "{ <e: 1> }" << " expected" << std::endl;



    WordleAssistant wa3(5);

    wa3.load_attempt({"hello", "#+###"});

    std::cout << domains_to_str(wa3.get_domains()) << std::endl;
    std::cout << must_be_present_to_str(wa3.get_must_be_present()) << std::endl;
    //std::cout << "{ <e: 1> }" << " expected" << std::endl;

    wa3.load_attempt({"enemy", "++###"});

    std::cout << domains_to_str(wa3.get_domains()) << std::endl;
    std::cout << must_be_present_to_str(wa3.get_must_be_present()) << std::endl;
    //std::cout << "{ <e: 1> <n: 1> }" << " expected" << std::endl;

    wa3.load_attempt({"banes", "##++#"}); //Potential error here, could infer 'e' to be green in row 5?

    std::cout << domains_to_str(wa3.get_domains()) << std::endl;
    std::cout << must_be_present_to_str(wa3.get_must_be_present()) << std::endl;
    //std::cout << "{ <e: 1> <n: 1> }" << " expected" << std::endl;

    wa3.load_attempt({"plane", "###+="});

    std::cout << domains_to_str(wa3.get_domains()) << std::endl;
    std::cout << must_be_present_to_str(wa3.get_must_be_present()) << std::endl;
    //std::cout << "{ <e: 1> <n: 1> }" << " expected" << std::endl;

    wa3.load_attempt({"nixie", "=###="});

    std::cout << domains_to_str(wa3.get_domains()) << std::endl;
    std::cout << must_be_present_to_str(wa3.get_must_be_present()) << std::endl;
    //std::cout << "{ <e: 1> <n: 1> }" << " expected" << std::endl;

    wa3.load_attempt({"nudge", "====="});

    std::cout << domains_to_str(wa3.get_domains()) << std::endl;
    std::cout << must_be_present_to_str(wa3.get_must_be_present()) << std::endl;
    //std::cout << "{ <d: 1> <e: 1> <f: 1> <g: 1> <u: 1> }" << " expected" << std::endl;



    WordleAssistant wa4(3);

    wa4.load_attempt({"fee", "#+="});

    std::cout << domains_to_str(wa4.get_domains()) << std::endl;
    std::cout << must_be_present_to_str(wa4.get_must_be_present()) << std::endl;
    //std::cout << "{ <e: 2> }" << " expected" << std::endl;

    WordleAssistant wa5(3);

    wa5.load_attempt({"eef", "=+#"});

    std::cout << domains_to_str(wa5.get_domains()) << std::endl;
    std::cout << must_be_present_to_str(wa5.get_must_be_present()) << std::endl;
    //std::cout << "{ <e: 2> }" << " expected" << std::endl;

    WordleAssistant wa6(3);

    wa6.load_attempt({"fee", "#=="});

    std::cout << domains_to_str(wa6.get_domains()) << std::endl;
    std::cout << must_be_present_to_str(wa6.get_must_be_present()) << std::endl;
    //std::cout << "{ <e: 2> }" << " expected" << std::endl;

    WordleAssistant wa7(4);

    wa7.load_attempt({"ffee", "##++"});

    std::cout << domains_to_str(wa7.get_domains()) << std::endl;
    std::cout << must_be_present_to_str(wa7.get_must_be_present()) << std::endl;
    //std::cout << "{ <e: 2> }" << " expected" << std::endl;



    WordleAssistant wa8(5);

    wa8.load_attempt({"audio", "+#=##"});

    std::cout << domains_to_str(wa8.get_domains()) << std::endl;
    std::cout << must_be_present_to_str(wa8.get_must_be_present()) << std::endl;
    //std::cout << "{ <a: 1> <d: 1> }" << " expected" << std::endl;

    wa8.load_attempt({"baddy", "#==##"});

    std::cout << domains_to_str(wa8.get_domains()) << std::endl;
    std::cout << must_be_present_to_str(wa8.get_must_be_present()) << std::endl;
    //std::cout << "{ <a: 1> <d: 1> }" << " expected" << std::endl;

    wa8.load_attempt({"jaded", "#==+#"});

    std::cout << domains_to_str(wa8.get_domains()) << std::endl;
    std::cout << must_be_present_to_str(wa8.get_must_be_present()) << std::endl;
    //std::cout << "{ <a: 1> <d: 1> <e: 1> }" << " expected" << std::endl;

    wa8.load_attempt({"padle", "#===="});

    std::cout << domains_to_str(wa8.get_domains()) << std::endl;
    std::cout << must_be_present_to_str(wa8.get_must_be_present()) << std::endl;
    //std::cout << "{ <a: 1> <d: 1> <e: 1> <l: 1> }" << " expected" << std::endl;

    wa8.load_attempt({"ladle", "====="});

    std::cout << domains_to_str(wa8.get_domains()) << std::endl;
    std::cout << must_be_present_to_str(wa8.get_must_be_present()) << std::endl;
    //std::cout << "{ <a: 1> <d: 1> <e: 1> <l: 2> }" << " expected" << std::endl;



    WordleAssistant wa9(4);

    wa9.load_attempt({"baaa", "#+=#"});

    std::cout << domains_to_str(wa9.get_domains()) << std::endl;
    std::cout << must_be_present_to_str(wa9.get_must_be_present()) << std::endl;
    //std::cout << "{ <a: 2> }" << " expected" << std::endl;

    wa9.load_attempt({"adaa", "===#"});

    std::cout << domains_to_str(wa9.get_domains()) << std::endl;
    std::cout << must_be_present_to_str(wa9.get_must_be_present()) << std::endl;
    //std::cout << "{ <a: 2> <d: 1> }" << " expected" << std::endl;

    wa9.load_attempt({"adam", "===="});

    std::cout << domains_to_str(wa9.get_domains()) << std::endl;
    std::cout << must_be_present_to_str(wa9.get_must_be_present()) << std::endl;
    //std::cout << "{ <a: 2> <d: 1> <m: 1> }" << " expected" << std::endl;



    WordleAssistant wa10(5);

    wa10.load_attempt({"rrrre", "+==#+"});

    std::cout << domains_to_str(wa10.get_domains()) << std::endl;
    std::cout << must_be_present_to_str(wa10.get_must_be_present()) << std::endl;
    //std::cout << "{ <e: 1> <r: 3> }" << " expected" << std::endl;

    wa10.load_attempt({"error", "====="});

    std::cout << domains_to_str(wa10.get_domains()) << std::endl;
    std::cout << must_be_present_to_str(wa10.get_must_be_present()) << std::endl;
    //std::cout << "{ <e: 1> <o: 1> <r: 3> }" << " expected" << std::endl;

    WordleAssistant wa11(6);
    
    wa11.load_attempt({"xxaaaa", "##++=#"});

    std::cout << domains_to_str(wa11.get_domains()) << std::endl;
    std::cout << must_be_present_to_str(wa11.get_must_be_present()) << std::endl;
    //std::cout << "{ <a: 3> }" << " expected" << std::endl;

    wa11.load_attempt({"aarran", "======"});

    std::cout << domains_to_str(wa11.get_domains()) << std::endl;
    std::cout << must_be_present_to_str(wa11.get_must_be_present()) << std::endl;
    //std::cout << "{ <a: 3> <n: 1> <r: 2> }" << " expected" << std::endl;



    //Same letter, different colours tests
    //Yellow - Grey Test
    WordleAssistant wa12(5);

    wa12.load_attempt({"xxxaa", "+####"});

    std::cout << domains_to_str(wa12.get_domains()) << std::endl;
    std::cout << must_be_present_to_str(wa12.get_must_be_present()) << std::endl;

    //Green - Grey Test
    WordleAssistant wa13(5);

    wa13.load_attempt({"axxaa", "#=###"});

    std::cout << domains_to_str(wa13.get_domains()) << std::endl;
    std::cout << must_be_present_to_str(wa13.get_must_be_present()) << std::endl;

    //Grey - Green Test
    WordleAssistant wa14(5);

    wa14.load_attempt({"xxxaa", "#=###"});

    std::cout << domains_to_str(wa14.get_domains()) << std::endl;
    std::cout << must_be_present_to_str(wa14.get_must_be_present()) << std::endl;

    //Yellow - Grey - Green Test
    WordleAssistant wa15(5);

    wa15.load_attempt({"xxxaa", "+#=##"});

    std::cout << domains_to_str(wa15.get_domains()) << std::endl;
    std::cout << must_be_present_to_str(wa15.get_must_be_present()) << std::endl;

    //Yellow - Green - Grey Test
    WordleAssistant wa16(5);

    wa16.load_attempt({"xxxaa", "+=###"});

    std::cout << domains_to_str(wa16.get_domains()) << std::endl;
    std::cout << must_be_present_to_str(wa16.get_must_be_present()) << std::endl;

    //Green - Yellow - Grey Test
    WordleAssistant wa17(5);

    wa17.load_attempt({"xxxaa", "=+###"});

    std::cout << domains_to_str(wa17.get_domains()) << std::endl;
    std::cout << must_be_present_to_str(wa17.get_must_be_present()) << std::endl;


    //Playing the game
    WordleAssistant wa18(5);
    
    std::cout << wa18.compatible_with_attempts("wordy") << std::endl; //Expect 1

    wa18.load_attempt({"wordy", "#=++#"});

    std::cout << domains_to_str(wa18.get_domains()) << std::endl;
    std::cout << must_be_present_to_str(wa18.get_must_be_present()) << std::endl;

    std::cout << wa18.compatible_with_attempts("doors") << std::endl; //Expect 1

    wa18.load_attempt({"doors", "+=#+#"});

    std::cout << domains_to_str(wa18.get_domains()) << std::endl;
    std::cout << must_be_present_to_str(wa18.get_must_be_present()) << std::endl;

    std::cout << wa18.compatible_with_attempts("coder") << std::endl; //Expect 1

    wa18.load_attempt({"coder", "#=+#+"});

    std::cout << domains_to_str(wa18.get_domains()) << std::endl;
    std::cout << must_be_present_to_str(wa18.get_must_be_present()) << std::endl;

    std::cout << wa18.compatible_with_attempts("robed") << std::endl; //Expect 0

    wa18.load_attempt({"robed", "==##="});

    std::cout << domains_to_str(wa18.get_domains()) << std::endl;
    std::cout << must_be_present_to_str(wa18.get_must_be_present()) << std::endl;

    std::cout << wa18.compatible_with_attempts("round") << std::endl; //Expect 1

    wa18.load_attempt({"round", "====="});

    std::cout << domains_to_str(wa18.get_domains()) << std::endl;
    std::cout << must_be_present_to_str(wa18.get_must_be_present()) << std::endl;



    //Playing again
    WordleAssistant wa19(5);
    
    std::cout << wa19.compatible_with_attempts("wordy") << std::endl; //Expected 1

    wa19.load_attempt({"wordy", "#####"});

    std::cout << domains_to_str(wa19.get_domains()) << std::endl;
    std::cout << must_be_present_to_str(wa19.get_must_be_present()) << std::endl;
    
    std::cout << wa19.compatible_with_attempts("times") << std::endl; //Expected 1

    wa19.load_attempt({"times", "+##++"});

    std::cout << domains_to_str(wa19.get_domains()) << std::endl;
    std::cout << must_be_present_to_str(wa19.get_must_be_present()) << std::endl;

    std::cout << wa19.compatible_with_attempts("seats") << std::endl; //Expected 0

    wa19.load_attempt({"seats", "+++=#"});

    std::cout << domains_to_str(wa19.get_domains()) << std::endl;
    std::cout << must_be_present_to_str(wa19.get_must_be_present()) << std::endl;

    std::cout << wa19.compatible_with_attempts("acute") << std::endl; //Expected 0

    wa19.load_attempt({"acute", "+##=="});

    std::cout << domains_to_str(wa19.get_domains()) << std::endl;
    std::cout << must_be_present_to_str(wa19.get_must_be_present()) << std::endl;

    std::cout << wa19.compatible_with_attempts("haste") << std::endl; //Expected 1

    wa19.load_attempt({"haste", "#===="});

    std::cout << domains_to_str(wa19.get_domains()) << std::endl;
    std::cout << must_be_present_to_str(wa19.get_must_be_present()) << std::endl;

    std::cout << wa19.compatible_with_attempts("baste") << std::endl; //Expected 1

    wa19.load_attempt({"baste", "====="});

    std::cout << domains_to_str(wa19.get_domains()) << std::endl;
    std::cout << must_be_present_to_str(wa19.get_must_be_present()) << std::endl;



    WordleAssistant wa20(5);
    
    std::cout << wa20.compatible_with_attempts("wordy") << std::endl; //Expected 1

    wa20.load_attempt({"wordy", "#####"});

    std::cout << domains_to_str(wa20.get_domains()) << std::endl;
    std::cout << must_be_present_to_str(wa20.get_must_be_present()) << std::endl;
    
    std::cout << wa20.compatible_with_attempts("times") << std::endl; //Expected 1

    wa20.load_attempt({"times", "###++"});

    std::cout << domains_to_str(wa20.get_domains()) << std::endl;
    std::cout << must_be_present_to_str(wa20.get_must_be_present()) << std::endl;

    std::cout << wa20.compatible_with_attempts("esxxx") << std::endl; //Expected 1
    std::cout << wa20.compatible_with_attempts("xxxse") << std::endl; //Expected 1
    std::cout << wa20.compatible_with_attempts("esttt") << std::endl; //Expected 0
    std::cout << wa20.compatible_with_attempts("tttse") << std::endl; //Expected 0



    WordleAssistant wa21(5);

    std::cout << wa21.compatible_with_attempts("xxoox") << std::endl; //Expected 1

    wa21.load_attempt({"xxoox", "##=##"});

    std::cout << domains_to_str(wa21.get_domains()) << std::endl;
    std::cout << must_be_present_to_str(wa21.get_must_be_present()) << std::endl;

    std::cout << wa21.compatible_with_attempts("yyoyy") << std::endl; //Expected 1
    std::cout << wa21.compatible_with_attempts("yooyy") << std::endl; //Expected 0
    std::cout << wa21.compatible_with_attempts("yoyyy") << std::endl; //Expected 0
    std::cout << wa21.compatible_with_attempts("yyooy") << std::endl; //Expected 0



    WordleAssistant wa22(5);
    
    std::cout << wa22.compatible_with_attempts("wordy") << std::endl; //Expect 1

    wa22.load_attempt({"wordy", "#=++#"});

    std::cout << domains_to_str(wa22.get_domains()) << std::endl;
    std::cout << must_be_present_to_str(wa22.get_must_be_present()) << std::endl;

    std::cout << wa22.compatible_with_attempts("doors") << std::endl; //Expect 1
    std::cout << wa22.compatible_with_attempts("doxrs") << std::endl; //Expect 1

    WordleAssistant wa23(5);
    
    std::cout << wa23.compatible_with_attempts("woody") << std::endl; //Expect 1

    wa23.load_attempt({"woody", "#=++#"});

    std::cout << domains_to_str(wa23.get_domains()) << std::endl;
    std::cout << must_be_present_to_str(wa23.get_must_be_present()) << std::endl;

    std::cout << wa23.compatible_with_attempts("doors") << std::endl; //Expect 0
    std::cout << wa23.compatible_with_attempts("doxrs") << std::endl; //Expect 0
    std::cout << wa23.compatible_with_attempts("doxro") << std::endl; //Expect 1



    WordleAssistant wa24(5);
    
    wa24.load_attempt({"ssxxx", "+####"});

    std::cout << domains_to_str(wa24.get_domains()) << std::endl;
    std::cout << must_be_present_to_str(wa24.get_must_be_present()) << std::endl;

    std::cout << wa24.compatible_with_attempts("ysyyy") << std::endl; //Expected 0
    std::cout << wa24.compatible_with_attempts("syyyy") << std::endl; //Expected 0
    std::cout << wa24.compatible_with_attempts("yysyy") << std::endl; //Expected 1
    std::cout << wa24.compatible_with_attempts("yyssy") << std::endl; //Expected 0



    WordleAssistant wa25(5);
    
    wa25.load_attempt({"yxxxy", "#==##"});

    std::cout << domains_to_str(wa25.get_domains()) << std::endl;
    std::cout << must_be_present_to_str(wa25.get_must_be_present()) << std::endl;

}