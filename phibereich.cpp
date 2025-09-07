#include <iostream>
#include <string>
#include <stdexcept>
#include <chrono>
#include <sstream>
#include <boost/multiprecision/gmp.hpp>
#include <vector>
#include <thread>

namespace mp = boost::multiprecision;
using high_prec_float = mp::number<mp::gmp_float<0>>;

void print_usage(const char* prog_name) {
    std::cerr << "Benutzung:\n"
              << "  " << prog_name << " <Anzahl_der_Nachkommastellen>\n"
              << "  " << prog_name << " <Startstelle> <Endstelle>\n"
              << "  " << prog_name << " -c <Anzahl_der_Nachkommastellen>\n";
}

void stream_decimals(const std::string& decimals, int count) {
    for (int i = 0; i < count; ++i) {
        if (i < (int)decimals.length()) {
            std::cout << decimals[i] << std::flush;
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        } else {
            break;
        }
    }
    std::cout << std::endl;
}

int main(int argc, char* argv[]) {
    std::vector<std::string> args(argv + 1, argv + argc);

    bool stream_mode = false;
    if (!args.empty() && args[0] == "-c") {
        stream_mode = true;
        args.erase(args.begin());
    }

    if (args.empty() || args.size() > 2 || (stream_mode && args.size() != 1)) {
        print_usage(argv[0]);
        return 1;
    }

    try {
        if (stream_mode) {
            int digits = std::stoi(args[0]);
            if (digits <= 0) throw std::invalid_argument("Anzahl muss positiv sein.");

            high_prec_float::default_precision(digits * 3.32193 + 16);

            auto start = std::chrono::high_resolution_clock::now();

            high_prec_float phi = (1 + mp::sqrt(high_prec_float(5))) / 2;

            auto end = std::chrono::high_resolution_clock::now();
            std::chrono::duration<double> duration = end - start;
            
            std::cerr << "Berechnung dauerte " << duration.count() << " Sekunden." << std::endl;

            std::ostringstream oss;
            oss.precision(digits + 1);
            oss << phi;
            std::string phi_str = oss.str();

            size_t dot = phi_str.find('.');
            if (dot == std::string::npos) {
                std::cerr << "Keine Nachkommastellen gefunden." << std::endl;
                return 1;
            }
            std::string decimals = phi_str.substr(dot + 1);
            
            stream_decimals(decimals, digits);

            return 0;

        } else if (args.size() == 1) {
            // Modus: gesamte Zahl bis N Nachkommastellen
            int digits = std::stoi(args[0]);
            if (digits <= 0) throw std::invalid_argument("Anzahl muss positiv sein.");

            high_prec_float::default_precision(digits * 3.32193 + 16);

            auto start = std::chrono::high_resolution_clock::now();

            high_prec_float one = 1;
            high_prec_float five = 5;
            high_prec_float phi = (one + mp::sqrt(five)) / 2;

            auto end = std::chrono::high_resolution_clock::now();
            std::chrono::duration<double> duration = end - start;

            std::cout.precision(digits + 1);
            std::cout << phi << std::endl;
            std::cerr << "\nBerechnung dauerte " << duration.count() << " Sekunden." << std::endl;
            return 0;
        } else { // args.size() == 2
            // Modus: nur Teilbereich ausgeben
            int start_pos = std::stoi(args[0]);
            int end_pos = std::stoi(args[1]);
            if (start_pos <= 0 || end_pos <= 0 || end_pos < start_pos) {
                throw std::invalid_argument("Bereich ungueltig.");
            }

            high_prec_float::default_precision(end_pos * 3.32193 + 16);

            auto t1 = std::chrono::high_resolution_clock::now();

            high_prec_float phi = (1 + mp::sqrt(high_prec_float(5))) / 2;

            auto t2 = std::chrono::high_resolution_clock::now();
            std::chrono::duration<double> duration = t2 - t1;

            std::ostringstream oss;
            oss.precision(end_pos + 1);
            oss << phi;
            std::string phi_str = oss.str();

            size_t dot = phi_str.find('.');
            if (dot == std::string::npos) {
                std::cerr << "Keine Nachkommastellen gefunden." << std::endl;
                return 1;
            }
            std::string decimals = phi_str.substr(dot + 1);

            if (end_pos > (int)decimals.size()) {
                std::cerr << "Nicht genug Nachkommastellen berechnet." << std::endl;
                return 1;
            }

            std::cout << decimals.substr(start_pos - 1, end_pos - start_pos + 1) << std::endl;
            std::cerr << "\nBerechnung dauerte " << duration.count() << " Sekunden." << std::endl;
            return 0;
        }
    } catch (const std::exception& e) {
        std::cerr << "Fehler: " << e.what() << std::endl;
        print_usage(argv[0]);
        return 1;
    }
}
