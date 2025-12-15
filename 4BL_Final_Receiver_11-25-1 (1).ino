#include <arduinoFFT.h>
#include <vector>
#include <string>
#include <unordered_map>
const uint16_t samples = 1024; //
const float samplingFrequency = 25000;
const uint8_t amplitude = 100;
bool finalPrinted = false;

float vReal[samples];
float vImag[samples];//
unsigned int sampling_period_us = round(1000000 * (1.0 / samplingFrequency));
ArduinoFFT<float> FFT = ArduinoFFT<float>(vReal, vImag, samples, samplingFrequency);
const int micpin = 33;
int mic;
const int baseline =  (int) ((2.5/5)*1023); 
double prev = 0;
double prev2 = 0;
double prev3 = 0;
bool up = false;
int ct = 0;
double space = 0;
double prevspace = 0;
std::vector<int> myvec;

std::unordered_map<std::string, char> morseToChar = {
    // Letters A–Z
    {".-", 'A'},
    {"-...", 'B'},
    {"-.-.", 'C'},
    {"-..", 'D'},
    {".", 'E'},
    {"..-.", 'F'},
    {"--.", 'G'},
    {"....", 'H'},
    {"..", 'I'},
    {".---", 'J'},
    {"-.-", 'K'},
    {".-..", 'L'},
    {"--", 'M'},
    {"-.", 'N'},
    {"---", 'O'},
    {".--.", 'P'},
    {"--.-", 'Q'},
    {".-.", 'R'},
    {"...", 'S'},
    {"-", 'T'},
    {"..-", 'U'},
    {"...-", 'V'},
    {".--", 'W'},
    {"-..-", 'X'},
    {"-.--", 'Y'},
    {"--..", 'Z'},

    // Numbers 0–9
    {"-----", '0'},
    {".----", '1'},
    {"..---", '2'},
    {"...--", '3'},
    {"....-", '4'},
    {".....", '5'},
    {"-....", '6'},
    {"--...", '7'},
    {"---..", '8'},
    {"----.", '9'}
};
//int amplitude;
char printLetter(std::vector<int> myvec){
  std::string curletter = "";
  std::string finalword = "";
  char temp = 'a';
  int veclength = myvec.size();
  /*double sum = 0.0;
  for (int i = 0; i<veclength; i++){
    sum+=myvec[i];
  }
  double avg = sum/veclength;*/
  for (int i = 0; i<veclength; i++){
    if (myvec[i] == -1){
      break;
    }
    else if (myvec[i]>=0 && myvec[i] < 20){
      curletter+=".";
    }
    else{
      curletter+="-";
    }
  }
  if (!curletter.empty()) {
    temp = morseToChar[curletter];
  }
  return temp;
}
const char* printvec(std::vector<int> myvec){
  std::string toprint = "";
  int veclength = myvec.size();
  for (int ind = 0; ind < veclength; ind++){
    if (myvec[ind] == -1){
      toprint = toprint + "space ";
    }
    else{
      toprint = toprint + std::to_string(myvec[ind]) + " ";
    }
  }
  return toprint.c_str();
}
double prevavg (double p1, double p2, double p3){
  return (p1+p2+p3)/3;
}
void setup() {
  Serial.begin(9600);
}

void loop() {
  unsigned long microseconds;
  for (int i = 0; i < samples; i++) {
    microseconds = micros();
    vReal[i] = (double) analogRead(micpin);
    vImag[i] = 0;
    while (micros() < (microseconds + sampling_period_us)) {
      
    }
  }
  FFT.windowing(vReal, samples, FFT_WIN_TYP_HAMMING, FFT_FORWARD);
  FFT.compute(vReal, vImag, samples, FFT_FORWARD);
  FFT.complexToMagnitude(vReal, vImag, samples);
  double peakFrequency = FFT.majorPeak(vReal, samples, samplingFrequency);
  //Serial.println(peakFrequency);
  if (prev > 0 && prev2 > 0 && prev3 > 0){
    if (!up){
      if (prevspace > 0 && space/prevspace >= 9){
        //Serial.println(printvec(myvec));
        //Serial.println("reached");
        if (!finalPrinted) {
          char final_to_print = printLetter(myvec);
          if (final_to_print != 'a'){
            Serial.println(final_to_print);
        }
        myvec.clear();
        finalPrinted = true;
      }
     }
     else {
      finalPrinted = false;
     }
      if (peakFrequency/prevavg(prev, prev2, prev3) > 5){
        up = true;
        ct = 1;
        if (prevspace > 0 && space/prevspace >= 5){
          myvec.push_back(-1);
          char to_print = printLetter(myvec);
          if (to_print != 'a'){
            Serial.println(to_print);
          }
          myvec.clear();
        }
        prevspace = space;
        space = 0;
      }
      else{
        space++;
      }
    }
    else {
      if (prevavg(prev, prev2, prev3)/peakFrequency > 5){
        up = false;
        myvec.push_back(ct);
        //Serial.println(printvec(myvec)); 
        ct = 0;
      }
      else{
        ct++;
      }
    }
  }
  prev3 = prev2;
  prev2 = prev;
  prev = peakFrequency;

  //mic = analogRead(micpin);
  //amplitude = abs(mic-baseline);
  //Serial.println(amplitude);

}
