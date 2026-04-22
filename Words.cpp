//-----------------------------------------------------------------------------
// Words.cpp
// Recreates the functionality of pa1 Words.c using the Dictionary ADT.
//-----------------------------------------------------------------------------

#include <iostream>
#include <fstream>
#include <string>
#include <cctype>
#include "Dictionary.h"

using namespace std;

int main(int argc, char* argv[]){
   if(argc != 3){
      cerr << "Usage: " << argv[0] << " <input file> <output file>" << endl;
      return EXIT_FAILURE;
   }

   ifstream in(argv[1]);
   ofstream out(argv[2]);

   if(!in.is_open()){
      cerr << "Unable to open file " << argv[1] << " for reading" << endl;
      return EXIT_FAILURE;
   }

   if(!out.is_open()){
      cerr << "Unable to open file " << argv[2] << " for writing" << endl;
      return EXIT_FAILURE;
   }

   Dictionary D;
   string line;
   string word;
   int index = 0;

   while(getline(in, line)){
      word.clear();

      for(size_t i = 0; i < line.length(); i++){
         if(isalpha((unsigned char)line[i])){
            word += line[i];
         }else{
            if(!word.empty()){
               if(!D.contains(word)){
                  D.setValue(word, index);
                  index++;
               }
               word.clear();
            }
         }
      }

      if(!word.empty()){
         if(!D.contains(word)){
            D.setValue(word, index);
            index++;
         }
      }
   }

   out << "(";
   D.begin();
   while(D.hasCurrent()){
      out << D.currentVal();
      D.next();
      if(D.hasCurrent()){
         out << ", ";
      }
   }
   out << ")" << endl << endl;

   for(D.begin(); D.hasCurrent(); D.next()){
      out << D.currentKey() << endl;
   }

   in.close();
   out.close();

   return EXIT_SUCCESS;
}