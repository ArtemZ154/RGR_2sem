#include "EnigmaCipher.h"
#include <stdexcept>
#include <algorithm>
#include <sstream>
#include <random>
#include <chrono>

// --- Rotor Class Implementation ---

// Standard Enigma I-III rotor wirings and notches
// A=0, B=1, ..., Z=25
const std::string ROTOR_I_WIRING =   "EKMFLGDQVZNTOWYHXUSPAIBRCJ"; // Notch at Q (16)
const std::string ROTOR_II_WIRING =  "AJDKSIRUXBLHWTMCQGZNPYFVOE"; // Notch at E (4)
const std::string ROTOR_III_WIRING = "BDFHJLCPRTXVZNYEIWGAKMUSQO"; // Notch at V (21)

// Standard Reflector B wiring
const std::string REFLECTOR_B_WIRING = "YRUHQSLDPXNGOKMIEBFZCWVJAT";

EnigmaCipher::Rotor::Rotor(const std::string& mapping, char notch)
    : wiring(mapping), notchChar(notch), position(0) {
    // Generate reverse wiring for backward pass
    reverse_wiring.resize(26);
    for (int i = 0; i < 26; ++i) {
        reverse_wiring[wiring[i] - 'A'] = static_cast<char>('A' + i);
    }
}

void EnigmaCipher::Rotor::rotate() {
    position = (position + 1) % 26;
}

int EnigmaCipher::Rotor::forward(int pin) {
    // Apply rotor's current position offset
    int shifted_pin = (pin + position) % 26;
    int output_char_val = wiring[shifted_pin] - 'A';
    // Remove rotor's current position offset
    return (output_char_val - position + 26) % 26;
}

int EnigmaCipher::Rotor::backward(int pin) {
    // Apply rotor's current position offset
    int shifted_pin = (pin + position) % 26;
    int output_char_val = reverse_wiring[shifted_pin] - 'A';
    // Remove rotor's current position offset
    return (output_char_val - position + 26) % 26;
}

bool EnigmaCipher::Rotor::isAtNotch() const {
    return (position == (notchChar - 'A'));
}

void EnigmaCipher::Rotor::setPosition(int pos) {
    if (pos < 0 || pos >= 26) {
        throw std::out_of_range("Rotor position must be between 0 and 25.");
    }
    position = pos;
}

int EnigmaCipher::Rotor::getPosition() const {
    return position;
}

// --- EnigmaCipher Class Implementation ---

EnigmaCipher::EnigmaCipher() {
    // Default setup: Rotors I, II, III
    rotors.emplace_back(ROTOR_I_WIRING, 'Q');
    rotors.emplace_back(ROTOR_II_WIRING, 'E');
    rotors.emplace_back(ROTOR_III_WIRING, 'V');

    // Setup Reflector B
    for (int i = 0; i < 26; ++i) {
        reflector[i] = REFLECTOR_B_WIRING[i] - 'A';
    }
}

void EnigmaCipher::setKey(const std::string& key) {
    // Key format: "RotorOrder-InitialPositions"
    // Example: "123-ABC" -> Rotor I, II, III; positions A, B, C
    // RotorOrder: 1-indexed rotor types (1, 2, 3 for I, II, III)
    // InitialPositions: 3 uppercase letters

    size_t dash_pos = key.find('-');
    if (dash_pos == std::string::npos || key.length() != 7) { // e.g., "123-ABC" is 7 chars
        throw std::invalid_argument("Invalid Enigma key format. Expected 'RotorOrder-InitialPositions' (e.g., '123-ABC').");
    }

    std::string rotor_order_str = key.substr(0, dash_pos);
    std::string initial_pos_str = key.substr(dash_pos + 1);

    if (rotor_order_str.length() != 3 || initial_pos_str.length() != 3) {
        throw std::invalid_argument("Invalid Enigma key format. Rotor order and initial positions must be 3 characters each.");
    }

    // Clear existing rotors and set up new ones based on order
    rotors.clear();
    for (char r_char : rotor_order_str) {
        int rotor_type = r_char - '0';
        switch (rotor_type) {
            case 1: rotors.emplace_back(ROTOR_I_WIRING, 'Q'); break;
            case 2: rotors.emplace_back(ROTOR_II_WIRING, 'E'); break;
            case 3: rotors.emplace_back(ROTOR_III_WIRING, 'V'); break;
            default:
                throw std::invalid_argument("Invalid rotor type in key. Only 1, 2, 3 are supported.");
        }
    }

    // Set initial positions
    for (int i = 0; i < 3; ++i) {
        if (!isupper(static_cast<unsigned char>(initial_pos_str[i]))) {
            throw std::invalid_argument("Initial positions must be uppercase letters (A-Z).");
        }
        rotors[i].setPosition(initial_pos_str[i] - 'A');
    }
}

std::string EnigmaCipher::generateKey() {
    std::random_device rd;
    std::mt19937 gen(rd());

    // Random rotor order (e.g., 123, 132, 213, etc.)
    std::vector<int> rotor_types = {1, 2, 3};
    std::shuffle(rotor_types.begin(), rotor_types.end(), gen);
    std::string rotor_order_str;
    for (int type : rotor_types) {
        rotor_order_str += std::to_string(type);
    }

    // Random initial positions
    std::uniform_int_distribution<> dis(0, 25);
    std::string initial_pos_str;
    for (int i = 0; i < 3; ++i) {
        initial_pos_str += static_cast<char>('A' + dis(gen));
    }

    return rotor_order_str + "-" + initial_pos_str;
}

void EnigmaCipher::rotateRotors() {
    // Standard Enigma stepping mechanism
    // Rightmost rotor (rotors[2]) always rotates
    // Middle rotor (rotors[1]) rotates if rotors[2] is at its notch OR if rotors[1] is at its notch (double stepping)
    // Leftmost rotor (rotors[0]) rotates if rotors[1] is at its notch

    bool rotor2_at_notch = rotors[2].isAtNotch();
    bool rotor1_at_notch = rotors[1].isAtNotch();

    rotors[2].rotate(); // Always rotate the rightmost rotor

    if (rotor2_at_notch) {
        rotors[1].rotate(); // Middle rotor rotates if rightmost hits its notch
    }
    if (rotor1_at_notch) { // Double stepping: if middle rotor is at its notch, it rotates again, and the leftmost rotor rotates
        rotors[1].rotate();
        rotors[0].rotate();
    }
}

char EnigmaCipher::processChar(char c) {
    if (!isupper(static_cast<unsigned char>(c))) {
        return c; // Only process uppercase letters
    }

    rotateRotors(); // Rotate rotors before processing each character

    int signal = c - 'A'; // Convert char to 0-25

    // Pass through rotors (forward)
    for (int i = rotors.size() - 1; i >= 0; --i) { // Right to left
        signal = rotors[i].forward(signal);
    }

    // Pass through reflector
    signal = reflector[signal];

    // Pass through rotors (backward)
    for (size_t i = 0; i < rotors.size(); ++i) { // Left to right
        signal = rotors[i].backward(signal);
    }

    return static_cast<char>('A' + signal); // Convert 0-25 back to char
}

std::string EnigmaCipher::process(const std::string& text) {
    if (rotors.empty()) {
        throw std::runtime_error("Enigma rotors are not configured. Set a key first.");
    }
    std::string result = "";
    for (char c : text) {
        result += processChar(c);
    }
    return result;
}

void EnigmaCipher::processStream(std::istream& in, std::ostream& out) {
    if (rotors.empty()) {
        throw std::runtime_error("Enigma rotors are not configured. Set a key first.");
    }
    char c;
    while (in.get(c)) {
        out.put(processChar(c));
    }
}

// Enigma is reciprocal, so encrypt and decrypt use the same logic
std::string EnigmaCipher::encrypt(const std::string& text) {
    return process(text);
}

std::string EnigmaCipher::decrypt(const std::string& text) {
    return process(text);
}

void EnigmaCipher::encrypt(std::istream& in, std::ostream& out) {
    processStream(in, out);
}

void EnigmaCipher::decrypt(std::istream& in, std::ostream& out) {
    processStream(in, out);
}
