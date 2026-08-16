#include <iostream> 
#include <vector>
#include <string>
#include <cstdlib> 
#include <ctime>    // Hoa actual
#include <thread>   // Pausas temporales
#include <chrono>   // Manejo de tiempo
#include <iomanip> // Dar fortmato al texto
#include <vector>

using namespace std; 


/* 
SENSOR            |    NORMAL        |         WARNING              |         CRITICAL
Temperature       |       < 100 C    |       100 < temp < 110       |         temp > 110
RPM               |       RPM < 6000 |       6000 < RPM < 7000      |         RPM > 7000
Voltage           |    12 < v < 16   |       11 < temp < 12         |          v < 11
Acceleration      |      
Speed             | */

struct Sensor{
    string name;
    float value;
    float minValue;
    float maxValue; 
    float normal2WarningValue;
    float warning2CritialValue;
    string unit;
    bool gatewayValidity;
    string controlECUMessage;
};


enum class ECUState{
    INIT,
    SELF_TEST,
    OPERATIONAL,
    DEGRADED,
    SAFE_STATE,
    SHUTDOWN
};

struct ECUGateway{};

int printOperationalMenu(int option);

int printCriticalMenu(int option);

bool gatewayECUValidity(Sensor sensor2check);

string controlECUValidateSensors(vector<Sensor> &sensors, ECUState &state);

void printPlatformStatus(vector<Sensor> &allSensors, ECUState state, string detectedCondition);

string getState(ECUState state);

int main (){
    ECUState state = ECUState::INIT;
    // SENSOR DECLARATION AND INITILIZATION. 

    vector<Sensor> sensors = {
            {
            "velocidad",    // Sensor name
            0,          // Sensor current value
            0,          // Minimum range of measure
            250,        // Maximum range of measure
            5,          // % Error to Normal to warning value     TBD
            10,         // % Error Warning to critical value   TBD
            "km/h",     // Speed unit
            false,         // gatewayECU Message
            ""          // controlECU Message
            },       
            {
            "rpm",      // Sensor name
            0,          // Sensor current value
            0,          // Minimum range of measure
            8000,       // Maximum range of measure
            6000,       // Normal to warning value
            7000,       // Warning to critical value
            "",         // RPM, but it matches with the sensor names
            false,         // gatewayECU Message
            ""          // controlECU Message
            },      
            {
            "temperatura",  // Sensor name
            0,              // Sensor current value
            -40,            // Minimum range of measure
            150,            // Maximum range of measure
            100,            // Normal to warning value
            110,            // Warning to critical value
            "C",            // Celcius degrees
            false,             // gatewayECU Message
            ""              // controlECU Message
            },          
            {
            "aceleracion",  // Sensor name
            0,              // Sensor current value
            0,              // Minimum range of measure
            100,            // Maximum range of measure
            5,              // Error % considered for warning value
            10,             // Error % considered for critical value
            "%",            // %
            false,             // gatewayECU Message
            ""              // controlECU Message
            },
            {
            "voltaje",  // Sensor name
            0,          // Sensor current value
            11,          // Min value of measure   
            16,         // Max value of measure
            12,          // Normal to warning value
            11,          // Warning to critical Value    
            "v",        // Units for volts
            false,         // gatewayECU Message
            ""          // controlECU Message        
            }
        };       

    state = ECUState::SELF_TEST; 
    string detectedCondition = "";

    int option = 0; 
    do{
        if (state == ECUState::SAFE_STATE){
            option = printCriticalMenu(option);
        }else{
        option = printOperationalMenu(option);
        }

        switch (option){
            case 1:    // Ingresar valores de seniales
                if(state == ECUState::SAFE_STATE){
                    break;
                }
                for(auto& sensor : sensors){
                    float tempValue;
                    cout << "Introduce un valor para " << sensor.name << " " << sensor.unit << ": ";
                    cin >> tempValue; 
                    sensor.value = tempValue;

                    sensor.gatewayValidity = gatewayECUValidity(sensor);
                    detectedCondition = controlECUValidateSensors(sensors, state);
                }

                break;
            case 2:    // Mostrar estado de sistema
                printPlatformStatus(sensors, state, detectedCondition);
                break;
            case 3:     // Reiniciar sistema
                state = ECUState::INIT;
                break;
            case 4:
                state = ECUState::SHUTDOWN;
            default:
                break;
        }

    }while(option != 4);

return 0;
}


int printOperationalMenu(int option){
    do{
        cout << "\n\n1. Ingresar valores de seniales: " << endl;
        cout << "2. Mostrar estado del sistema: " << endl; 
        cout << "3. Reiniciar sistema: " << endl;
        cout << "4. Salir: "; 
        cout << "\n\nSelecciona una opcion: [1 - 4]: " ; 
        cin>> option;
        if (option < 1 || option > 4){
            cout << "\nInvalid option \n";
        }
    }while(option < 1 || option > 4); 
    return option;
}

int printCriticalMenu(int option){

    cout << endl;
    cout << "====================================================" << endl;
    cout << "SYSYTEM IS IN CRICIAL MODE - LIMITED OPERATIONS" << endl;
    cout << "====================================================" << endl;

    do{
        cout << "2. Mostrar estado del sistema: " << endl; 
        cout << "3. Reiniciar sistema: " << endl;
        cout << "4. Salir: "; 
        cout << "\n\nSelecciona una opcion: [1 - 4]: " ; 
        cin>> option;
        if (option < 2 || option > 4){
            cout << "\nInvalid option \n";
        }
    }while(option < 1 || option > 4); 
    return option;
}





bool gatewayECUValidity(Sensor sensor2check){

    return (sensor2check.value >= sensor2check.minValue  && sensor2check.value <= sensor2check.maxValue);
}

string controlECUValidateSensors(vector<Sensor> &sensors, ECUState &state){
    //cout << "[DEBUG] controlECUValidateSensors     ..." << endl;
    int warningCount = 0;
    int criticalCount = 0;
    string detectedCondition = "";
    for (auto& sensor : sensors){
        if ((sensor.name=="temperatura" || sensor.name=="rpm") && sensor.gatewayValidity){
            if (sensor.value > sensor.normal2WarningValue && sensor.value < sensor.warning2CritialValue){
                warningCount++;
                detectedCondition = sensor.name + " alta\n";
                //cout << "[DEBUG - WARNING]" << sensor.name << " value: " << sensor.value << " is in warning range\n";
            }
            if(sensor.value >= sensor.warning2CritialValue){
                criticalCount++;
                detectedCondition = sensor.name + " alta\n";
                //cout << "[DEBUG - CRITICAL]" << sensor.name << " value: " << sensor.value << " is in critical range\n";
            }  
        }  
        if(sensor.name=="voltaje" && sensor.gatewayValidity){
            if (sensor.value < sensor.normal2WarningValue && sensor.value > sensor.warning2CritialValue){
                warningCount++;
                detectedCondition = sensor.name + " bajo\n";
                //cout << "[DEBUG - WARNING]" << sensor.name << " value: " << sensor.value << " is in warning range\n";
            }
            if(sensor.value <= sensor.warning2CritialValue){
                criticalCount++;
                detectedCondition = sensor.name + " bajo\n";
                //cout << "[DEBUG - CRITICAL]" << sensor.name << " value: " << sensor.value << " is in critical range\n";
            }  
        }
        if(sensor.name=="aceleracion" && sensor.gatewayValidity){


            float rpmValue = sensors[1].value;
            //cout << "[DEBUG] sensor[1] name: " << sensors[1].name << endl;
            //cout << "[DEBUG] aceleracion rpmValue: " << rpmValue << endl;


            // This is the % of the acceleration taken from the RPM value. 
            // For example, if the RPM is 4000, the centerpoint will be 50. 
            // The warning and critical values will be calculated based on this centerpoint.
            float centerpoint = rpmValue/80;  // this is in %

            float sensorError = abs(sensor.value - centerpoint);

            //cout << "[DEBUG] aceleracion centerpoint: " << centerpoint << endl;
            //cout << "[DEBUG] aceleracion sensorError: " << sensorError << endl;

            // if sensorError is smaller than the 5% the measure is considered valid.
            // If sensorError is between 5% and 10% the measure is considered warning.
            // If sensorError is greater than 10% the measure is considered critical.
            if (sensorError > 5 && sensorError < 10){
                warningCount++;
                detectedCondition = sensor.name + " fuera de rango\n";
                //cout << "[DEBUG - WARNING]" << sensor.name << " value: " << sensor.value << " is out of range\n";
            }

            if(sensorError >= 10){
                criticalCount++;
                detectedCondition = sensor.name + " fuera de rango\n";
                //cout << "[DEBUG - CRITICAL]" << sensor.name << " value: " << sensor.value << " is out of range\n";
            }
        }

        if(sensor.name=="velocidad" && sensor.gatewayValidity){
            float rpmValue = sensors[1].value;
            // This is the % of the speed taken from the RPM value. 
            // For example, if the RPM is 4000, the centerpoint will be 50. 
            // The warning and critical values will be calculated based on this centerpoint.
            float centerpoint = rpmValue/80;  // this is in %
            float speedPercentage = sensor.value*0.4;

            //cout << "[DEBUG] velocidad speedPercentage: " << speedPercentage << endl;
            //cout << "[DEBUG] velocidad centerpoint: " << centerpoint << endl;

            float sensorError = abs(speedPercentage - centerpoint);

            // if sensorError is smaller than the 5% the measure is considered valid.
            // If sensorError is between 5% and 10% the measure is considered warning.
            // If sensorError is greater than 10% the measure is considered critical.
            if (sensorError > (5) && sensorError < (10)){
                warningCount++;
                detectedCondition = sensor.name + " fuera de rango\n";
                //cout << "[DEBUG - WARNING]" << sensor.name << " value: " << sensor.value << " is out of range\n";
            }

            if(sensorError >= (10)){
                criticalCount++;
                detectedCondition = sensor.name + " fuera de rango\n";
                //cout << "[DEBUG - CRITICAL]" << sensor.name << " value: " << sensor.value << " is out of range\n";
            }
        }

        if (warningCount == 0 && criticalCount == 0){
            state = ECUState::OPERATIONAL;
        }else if(warningCount > 0 && criticalCount == 0){
            state = ECUState::DEGRADED;
        }else if(criticalCount > 0){
            state = ECUState::SAFE_STATE;       
        }
    }

    return detectedCondition;
}



void printPlatformStatus(vector<Sensor> &allSensors, ECUState state, string detectedCondition){
//system("clear"); 

        // ENCABEZADO
        cout << "====================================================" << endl; 
        cout << "           VEHICLE SENSOR MONITOR                              " << endl; 
        cout << "====================================================" << endl; 
        cout << "\n\nEstado Control ECU: " << getState(state) << "\n\n"; 


        cout << left
            << setw(20) << "Sensor"
            << setw(15) << "Value"
            << setw(20) << "Status"
            << endl; 
        cout << "----------------------------------------------------" << endl; 

        for (const auto& sensor : allSensors){
            
            string validity = "True"; 
            if (sensor.gatewayValidity){
                validity = "Valido";
            } else {
                validity = "Invalido";
            }
            cout << left            
            << setw(20) << sensor.name
            << setw(15) << sensor.value
            << setw(20) << validity
            << endl; 
        }

        if (!detectedCondition.empty()){
            cout << "\n\nCondiciones detectadas: \n" << detectedCondition << endl; 
        }

        cout << "\n====================================================\n";
        cout << " System Running - Monitoring Active\n";
        cout << "====================================================\n";

}

string getState(ECUState state){
    switch (state){
        case ECUState::INIT:
            return "INIT";
        case ECUState::SELF_TEST:
            return "SELF TEST";
        case ECUState::OPERATIONAL:
            return "OPERATIONAL";
        case ECUState::DEGRADED:
            return "DEGRADED";
        case ECUState::SAFE_STATE:
            return "SAFE STATE";
        case ECUState::SHUTDOWN:
            return "SHUTDOWN";
        default:
            return "UNKNOWN STATE";
    }
}