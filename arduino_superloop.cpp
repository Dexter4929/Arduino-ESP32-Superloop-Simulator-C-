// Filename: arduino_superloop.cpp
// Name: Dexter Martin
// Wed Dec 23 2026
// Learning how esp32 work using c++
// A super loop an infinite while(true) loop using std::chrono 
// (mimicking Arduino's millis()) to juggle 2 fake tasks at once.
// ==================== header files ===============================
#include <iostream> // for input/output
#include <iomanip>  // for output format
#include <chrono>   // for steady_clock / millis()

using namespace std;

// =============== symbolic constants ==============================


// =============== function prototype =============================
char intro_msg();
bool button_press();
long long millis();

int main() { 
    // variable declarations 
    char response;
    bool button_pressed = false;

    // call function to display the message to turn device on 
    response = intro_msg();
    // display user choice
    cout << "\nYou chose " << response << "." << endl;

    // Run if statement determined by response variable
    if (response == 'Y' || response == 'y' ){
        button_pressed = button_press();
    } else if (response == 'N' || response == 'n') 
    {
        cout << "\nPower button was not pressed power is off." << endl;
    }

    // if button_pressed is true which button_press() does make it true then 
    // 2 long long varaibles are set to equal 0
    // 1 bool variable of ledState set to false
    if (button_pressed) 
    {
        long long lastLedToggle = 0;
        long long lastTelemetry = 0;
        bool ledState = false;

        cout << "\nEntering superloop (press Ctrl+C to stop)..." << endl;

    // while loop to carry out the devices action 
    // in this case flash light every # of milliseconds 
    // while the long long variable now is equal to returned duration cast from millis() function 
        while (true)
        {
            // now 
            long long now = millis();

            // Task 1: Blink virtual LED every 500 ms
            if (now - lastLedToggle >= 500) {
                lastLedToggle = now;
                ledState = !ledState;
                cout << "[" << now << "ms] LED: " << (ledState ? "On" : "Off") << endl;
            }

            // Task 2: Print telemetry packet every 2000 ms
            if (now - lastTelemetry >= 2000) {
                lastTelemetry = now;
                cout << "[" << now << "ms] TEMP:24.5 | STATUS:OK" << endl;
            }
        }
    }
   
    
    // Format output 
   
    
    // display results

    return 0; 
}

// function definitions and code they run (names requoired - no colon until code done) 
char intro_msg() 
    // Purpose: Turns device on & off  
    // Precondition: 
    // Post-condition: Prints message if button pressed or not.
{    
    char response;

    cout  << "Turn device on? 'Y' or 'N'" << endl;
    cin >> response;

    return response;
}

bool button_press() 
    // Purpose: Turns device on. 
    // Precondition: 
    // Post-condition:
{    
    bool pressed = true;
    cout  << "\nPower button pressed." << endl;
    cout << "\nPowering on..." << endl;
    cout << "..." << endl;

    cout << "\nPower on." << endl;

    return pressed;

}

long long millis()
    // Purpose: Mimics Arduino's millis() using steady_clock
    // Precondition: none
    // Post-condition: returns milliseconds elapsed since first call
{
    using namespace std::chrono;
    static const auto start = steady_clock::now();
    return duration_cast<milliseconds>(steady_clock::now() - start).count();
}