#include "main.h"

using namespace std;

void Matrix::Matrix_Parsing(string s){

    //Clearing matrix before parsing
    n=0,m=0;
    Mat.clear();

    int len=s.size();
    if(len<3||s[0]!='['||s[len-1]!=']'){
        return Throw_ERROR();
    }
    vector<complex<float>>numbers;

    for(int i=1;i<len;){

        //Removing any excess whitespaces
        while(s[i]==' ')i++;
        string num="";

        //Extracting Number According to the format
        while(i<len && s[i]!=' ' && s[i]!=']' && s[i]!=';'){
            num+=s[i];
            i++;
        }

        //Complex Number Extraction
        complex<float>extracted_num;
        complex_extraction(num,extracted_num);
        numbers.push_back(extracted_num);

        //Remove any excess whitespaces
        while(s[i]==' ')i++;

        //Row has been ended
        if(s[i]==';'||s[i]==']'){
            //Whether the number of columns changed or not between different rows
            if(m>0 && m!=numbers.size()){
                return Throw_ERROR();
            }
            m=numbers.size();
            Mat.push_back(numbers);
            n++;
            numbers.clear();
            i++;
        }
    }
    return;
}
void Matrix::Matrix_Printing() const{

    cout<<'[';

    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){

            Print_Complex_Number(Mat[i][j]);
            if(j!=m-1)cout<<" ";
        }
        if(i!=n-1)cout<<';';
    }
    cout<<']';
}

// For testing only
// int main() {

//     Matrix mat1;
//     mat1.Matrix_Parsing("[1+3i -i;5 0.5i]");
//     // mat1.Matrix_Parsing("[1+3i -i;5]"); //ERROR
//     // mat1.Matrix_Printing();

//     return 0;
// }