// Micah Angell & Jaxon Gillham
#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
using namespace std;

// width of each column in the output table
const int COLUMN_WIDTH = 6;

// Display the results as a table
// table[j][i] holds the page in frame j after page request i
// fault[i] is true if page request i caused a page fault
void printTable(int pages[], int pageCount, int frameCount, int table[][100], bool fault[]) {

    cout << endl;

    // display the reference string across the top
    for (int i = 0; i < pageCount; i++) {
        cout << left << setw(COLUMN_WIDTH) << pages[i];
    }
    cout << endl;

    // display a line of dashes under the reference string
    for (int i = 0; i < pageCount * COLUMN_WIDTH; i++) {
        cout << "-";
    }
    cout << endl;

    // display one row for each frame
    for (int j = 0; j < frameCount; j++) {

        // display one column for each page request
        for (int i = 0; i < pageCount; i++) {

            // show the frame only if there was a page fault and the frame is not empty
            if (fault[i] == true && table[j][i] != -1) {
                cout << left << setw(COLUMN_WIDTH) << table[j][i];
            }
            // otherwise leave the column blank
            else {
                cout << left << setw(COLUMN_WIDTH) << " ";
            }
        }
        cout << endl;
    }
}

// FIFO page replacement implementation
int fifo(int pages[], int pageCount, int frameCount) {

	// variable declarations
    int frames[100];        // array to hold the frames
    int table[100][100];    // frame contents after each page request
	int nextToReplace = 0;  // index of the next frame to replace
	int pageFaults = 0;     // # of page faults
    bool fault[100];        // whether each page request caused a page fault


    // Initialize all memory frames as empty
    for (int i = 0; i < frameCount; i++) {
        frames[i] = -1;
    }

	// go through each page request
    for (int i = 0; i < pageCount; i++) {

        // assume the page is not found in the frames
        bool pageFound = false;

        // check every frame for the page
        for (int j = 0; j < frameCount; j++) {

            // checks if the page is already in the frame
            if (frames[j] == pages[i]) {
                pageFound = true;
                break;
            }
        }

        // If the page is not found, replace the next frame
        if (pageFound == false) {

			// increase the page fault count
			pageFaults++;

			// replace the next frame with the new page
            frames[nextToReplace] = pages[i];

            // move to the next frame
            nextToReplace++;

            // return to first frame if need be
            if (nextToReplace == frameCount) {
                nextToReplace = 0;
            }
        }


        // Record whether this request caused a page fault
        fault[i] = !pageFound;



        // Record whether this request caused a page fault
        fault[i] = !pageFound;

        // Save the contents of every frame after this page request
        for (int j = 0; j < frameCount; j++) {
            table[j][i] = frames[j];
        }
    }

    // Display the results using the same table function as Optimal
    printTable(pages, pageCount, frameCount, table, fault);

    return pageFaults;

}

// OPT implementation
int optimal(int pages[], int pageCount, int frameCount) {

    // variable declarations
    int frames[100];        // array to hold the frames
    int pageFaults = 0;     // # of page faults
    int table[100][100];    // frame contents after each page request      
    bool fault[100];        // whether each page request caused a page fault


    // Initialize all memory frames as empty
    for (int i = 0; i < frameCount; i++) {
        frames[i] = -1;
    }

    // go through each page request
    for (int i = 0; i < pageCount; i++) {

        // assume the page is not found in the frames
        bool pageFound = false;

        // check every frame for the page
        for (int j = 0; j < frameCount; j++) {

            // checks if the page is already in the frame
            if (frames[j] == pages[i]) {
                pageFound = true;
                break;
            }
        }

        // If the page is not found, pick a frame to replace
        if (pageFound == false) {

            // increase the page fault count
            pageFaults++;

            // index of the frame that will get the new page
            int replaceIndex = -1;

            // first, look for an empty frame
            for (int j = 0; j < frameCount; j++) {
                if (frames[j] == -1) {
                    replaceIndex = j;
                    break;
                }
            }

            // no empty frame, so find the page used farthest in the future
            if (replaceIndex == -1) {

                int farthest = -1;  // farthest next-use position found so far

                // check each page currently in memory
                for (int j = 0; j < frameCount; j++) {

                    // assume the page is never used again
                    int nextUse = pageCount;

                    // look ahead in the reference string for its next use
                    for (int k = i + 1; k < pageCount; k++) {
                        if (pages[k] == frames[j]) {
                            nextUse = k;
                            break;
                        }
                    }

                    // keep the frame whose next use is farthest away
                    // (ties go to the first frame found)
                    if (nextUse > farthest) {
                        farthest = nextUse;
                        replaceIndex = j;
                    }
                }
            }

            // replace the chosen frame with the new page
            frames[replaceIndex] = pages[i];
        }

        // record whether this request was a page fault
        fault[i] = !pageFound;

        // record the current contents of every frame
        for (int j = 0; j < frameCount; j++) {
            table[j][i] = frames[j];
        }
    }

        // display the results
        printTable(pages, pageCount, frameCount, table, fault);

        return pageFaults;
    

}

int main()
{
    // Variable declarations
	string fileName;        // name of the input file
	char algorithm;         // character representing the algorithm to use (F for FIFO, O for Optimal)
	char comma;             // character to read the commas in the input file
    int frameCount;         // number of frames
    int pages[100];         // array to hold the page requests
    int count = 0;          // number of page requests
    int pageFaults = 0;     // number of page faults from the chosen algorithm

    // Ask the user for the file name
    cout << "Enter file name: ";
    cin >> fileName;

    // Open the input file
    ifstream in_file(fileName + ".txt");

    // Read the algorithm character and frame count
    in_file >> algorithm >> comma >> frameCount;

    // Read each page request separated by commas
    while (in_file >> comma >> pages[count]) {
        count++;
    }

    // Close the input file
    in_file.close();

    // Determine which algorithm is being used
    if (algorithm == 'F') {
        cout << "\nFIFO Page Replacement (" << frameCount << " frames)" << endl;
        pageFaults = fifo(pages, count, frameCount);
    }
    else if (algorithm == 'O') {
        cout << "\nOptimal Page Replacement (" << frameCount << " frames)" << endl;
        pageFaults = optimal(pages, count, frameCount);
    }

    // display the number of page faults
    cout << "\nNumber of page faults: " << pageFaults << endl;

    // finish program
    return 0;
}
