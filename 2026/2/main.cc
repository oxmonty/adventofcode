#include <array>
#include <limits>
#include <iostream>
#include <unordered_map>
#include <map>
#include <stdexcept>
#include <string_view>

constexpr char ROBOT_PROGRAM[] =
    "obovrbrrorbybvborbybobrrbyoryyorbboyrybyyryvbyvoryyboyrbrvoobyrbroryoyobvvyooybb"
    "yvorvryvroororoooobbyvyryvboryyvbyvvorrbbryobooovvvyrvbobryyvbrobrrybbryrovbvoor"
    "ooyrrborbrobrrbyvrryyrooborvrvrvrrrbryroybbrybyorbvyrrrybybrroyborryoyrboobbyybb"
    "yyvooryrrbvvborybyrororovyvvroyboybvovovvbrvvvoybbrrryoryrbyrbroboyorboyvvyrvbrv"
    "yrorryoovyrbrrobrrooobybbbbbbyoyorryrrovbyybbbyroobbyryroorvbvrrbboyyyrvbobybvyb"
    "yyrrorbyyyyboyyybvryvoobvybovobrrrovbovrvoyrvvbyobbyorbbrybbyryyvovobororyrvyrrr"
    "oyyvbyyorrrrrbyyryyoovvrrovobovoyyrobboyobybvryybyybyrbovooyyvrrrbrrybooybrvyyor"
    "yyoroyybvyvorvvbyyoyvovbbyrvbovrbyvoyrvbvvooyoryyrrbbbyobovrvvyoyrrbyyrvvbybvyob"
    "ovbyyvorobrybbrorrbbbrvorvoyyybryrrrrbrobyyyrbbryvvobbbvybvvbrrbbrrrorrvyrbbrrbr"
    "rrbvbvbrbbbyvrorvoyovroyyryyvbbyybvoyybbyrobyobrbvbyybyyryrvbyrbrbrbyorybyyorryy"
    "brrbrbvyyvbbvyybvyoobyrvbovborbbyoybrrvyyvbyvrborvrbbbryvyryyoyvrvyrvyyrrybrorov"
    "ovbvvvobooyvrvbyyoyrybrrobbvybvvvbryobboyrbrbyoyvvvboybrbrbbobybyyrbroyvbyvovrvb"
    "vbooovovbryobovrrryoryrybrybbvrvyrbvybrbrobobbyovrbbrrbbbryyorrbbvbyyorvvrrbbbbo"
    "rbovvrovvorooorro";

// Operations
struct Waypoint {
    static constexpr int RED    = 0;
    static constexpr int ORANGE = 1;
    static constexpr int YELLOW = 2;
    static constexpr int GREEN  = 3;
    static constexpr int BLUE   = 4;
    static constexpr int VIOLET = 5;
    static constexpr int COUNT  = 6;
	
	static int from_char(char c) {
        switch (c) {
            case 'r': return RED;
            case 'o': return ORANGE;
            case 'y': return YELLOW;
            case 'g': return GREEN;
            case 'b': return BLUE;
            case 'v': return VIOLET;
            default:
                throw std::invalid_argument("Invalid waypoint");
        }
    }
};

int REARRANGE_FOR_OPTIMAL_DISTANCE = true;

int calculate_distance(int prev, int next) {
	if (next > prev) {
		return next - prev;
	}
	else if (next < prev) {
		return (next + Waypoint::COUNT - prev);
	}
	else {
		return Waypoint::COUNT;
	}
}

int get_robot_distance(std::string_view robot_program) {
	
	int total_distance{};
	char prev = 'r';

	for (auto &next : robot_program) {
		// t0 prev = "r", next = "o" distance = 1 "ro"
		// t1 prev = "o", next = "b" distnce = 3 "oygb"
		int distance_between = calculate_distance(Waypoint::from_char(prev), Waypoint::from_char(next)); 
		prev = next;
		total_distance += distance_between;		
	}
	
	return total_distance;
}


int main() {
	
	if (REARRANGE_FOR_OPTIMAL_DISTANCE) {
		std::unordered_map<char,int> frequency;
    	for (char operation : std::string_view{ROBOT_PROGRAM}) {
        	frequency[operation]++;
    	}				

		char prev = 'r';
		std::string optimal_robot_program;
		optimal_robot_program.push_back('r');

		for (char operation : std::string_view{ROBOT_PROGRAM}) {
			
			// t0 prev = "r", next = "o" but freq[r] = 246 , new_string = "rr"
			// t1 prev = "r", next = "
			if (frequency[prev] > 0) {
				optimal_robot_program.push_back(prev);
				--frequency[prev];
			}
			else {
				prev = Waypoint::from_char(operation);
			}

		}

        std::cout << optimal_robot_program << '\n';

        for (const auto& [operation, count] : frequency) {
            std::cout << operation << ": " << count << '\n';
        }
	}

	std::cout << get_robot_distance(ROBOT_PROGRAM) << '\n';
    return 0;
}

