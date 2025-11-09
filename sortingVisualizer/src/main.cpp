#include <SDL3/SDL.h>
#include <iostream>
#include <vector>
#include <thread>
#include <random>
#include <atomic>
#include <functional>

using namespace std;

const int W = 100, H = 100; // width (# of elements) and height (visual max bar height)

static atomic<bool> gQuit{false}; // global flag to stop threads when window closed
//MOST USEFUL FUNC.
//USED FOR EACH SORTING ALGO
// draw the current array state on the window
// red and blue parameters are indexes to highlight (comparison markers)
void draw_state(const vector<int>& v, SDL_Renderer* r, int red, int blue)
{
    SDL_SetRenderDrawColor(r, 0, 0, 0, 255); // BLACK SCREEN
    SDL_RenderClear(r);

    for (int x = 0; x < (int)v.size(); ++x) {
        if (x == red)       SDL_SetRenderDrawColor(r, 255, 0, 0, 255);   // red bar for selected element
        else if (x == blue) SDL_SetRenderDrawColor(r, 0, 128, 255, 255); // blue bar = comparison
        else                SDL_SetRenderDrawColor(r, 255, 255, 255, 255); // default: white

        SDL_RenderLine(r, (float)x, (float)(H - 1), (float)x, (float)(H - v[x])); // draw vertical bar
    }

    SDL_RenderPresent(r); // show updates on window
}


//    Existing sorts


// Bubble sort SIMPLE PROGRAM
void bubble_sort(vector<int> v, SDL_Renderer* renderer)
{
    for (int i = 0; i < (int)v.size() && !gQuit.load(); ++i) {
        for (int j = 0; j < (int)v.size() - i - 1 && !gQuit.load(); ++j) {
            if (v[j] > v[j + 1]) swap(v[j], v[j + 1]); // swap if wrong order
            draw_state(v, renderer, j, j + 1); // highlight two compared bars
            SDL_Delay(2); // delay so we can actually see something lol
        }
    }
    if (!gQuit.load()) draw_state(v, renderer, -1, -1); // redraw final state
}

// Selection sort: selects min element and places at front
void selection_sort(vector<int> v, SDL_Renderer* renderer)
{
    for (int i = 0; i < (int)v.size() && !gQuit.load(); ++i) {
        int minIdx = i;
        for (int j = i + 1; j < (int)v.size() && !gQuit.load(); ++j) {
            if (v[j] < v[minIdx]) minIdx = j; // update smallest index

            draw_state(v, renderer, minIdx, j); // highlight
            SDL_Delay(2);
        }
        if (minIdx != i) swap(v[i], v[minIdx]); // put min at correct position
        if (!gQuit.load()) draw_state(v, renderer, i, minIdx);
    }
    if (!gQuit.load()) draw_state(v, renderer, -1, -1);
}

//MERGE SORT

void merge_sort(vector<int> v, SDL_Renderer* r)
{
    vector<int> tmp(v.size()); // temporary buffer for merging

    function<void(int,int)> rec = [&](int L, int R){
        if (gQuit.load() || L >= R) return; // base case
        int M = (L + R) / 2;
        rec(L, M);     // sort left half   WE RE IMPLEMENT THE BASIC OF THE MERGE HERE
        rec(M + 1, R); // sort right half
        if (gQuit.load()) return;

        int i = L, j = M + 1, k = L;
        while ((i <= M || j <= R) && !gQuit.load()) {
            if (j > R || (i <= M && v[i] <= v[j])) tmp[k++] = v[i++];
            else                                   tmp[k++] = v[j++];

            draw_state(v, r, (i <= M ? i : M), (j <= R ? j : R)); // visual pointer
            SDL_Delay(2);
        }
        for (int t = L; t <= R && !gQuit.load(); ++t) {
            v[t] = tmp[t]; // copy back to original array
            draw_state(v, r, t, -1);
            SDL_Delay(1);
        }
    };

    rec(0, (int)v.size() - 1);
    if (!gQuit.load()) draw_state(v, r, -1, -1);
}

//    NEW: QUICK SORT (Lomuto)
//    In-place, avg O(n log n), worst O(n^2)
  

static int qs_partition(vector<int>& v, int L, int R, SDL_Renderer* r)
{
    int pivot = v[R]; // LAST INDEX BECOMES PIVOT
    int i = L;
    for (int j = L; j < R; ++j) {
        draw_state(v, r, j, R); // show pivot and scanning index
        if (v[j] <= pivot) {
            swap(v[i], v[j]); // move smaller element to left
            draw_state(v, r, i, j);
            ++i;
        }
        SDL_Delay(2);
    }
    swap(v[i], v[R]); // place pivot in final position
    draw_state(v, r, i, R);
    SDL_Delay(2);
    return i;
}

void quick_sort(vector<int> v, SDL_Renderer* r)
{
    function<void(int,int)> rec = [&](int L, int R){
        if (gQuit.load() || L >= R) return;
        int p = qs_partition(v, L, R, r); // partition and get pivot pos
        rec(L, p - 1); // left
        rec(p + 1, R); // right
    };
    rec(0, (int)v.size() - 1);
    if (!gQuit.load()) draw_state(v, r, -1, -1);
}


//    NEW: HEAP SORT
//    In-place, O(n log n)
//   

void heap_sort(vector<int> v, SDL_Renderer* r)
{
    auto siftDown = [&](int n, int i){
        while (!gQuit.load()) {
            int l = 2*i + 1, rr = 2*i + 2; // left and right children //basic max heap implementation
            int mx = i;
            if (l < n && v[l] > v[mx]) mx = l;
            if (rr < n && v[rr] > v[mx]) mx = rr;
            if (mx == i) break;
            swap(v[i], v[mx]); // swap with bigger child
            draw_state(v, r, i, mx);
            SDL_Delay(2);
            i = mx;
        }
    };

    int n = (int)v.size();
    for (int i = n/2 - 1; i >= 0 && !gQuit.load(); --i) { // build heap
        siftDown(n, i);
        draw_state(v, r, i, -1);
        SDL_Delay(1);
    }
    for (int end = n - 1; end > 0 && !gQuit.load(); --end) {
        swap(v[0], v[end]); // move max root to end
        draw_state(v, r, 0, end);
        SDL_Delay(2);
        siftDown(end, 0); // heapify again
        draw_state(v, r, 0, end);
        SDL_Delay(1);
    }
    if (!gQuit.load()) draw_state(v, r, -1, -1); 
}

int main()
{
    if (SDL_Init(SDL_INIT_VIDEO) < 0) { // init SDL for video rendering
        cerr << "SDL_Init failed: " << SDL_GetError() << "\n";
        return 1;
    }
    SDL_SetHint(SDL_HINT_RENDER_VSYNC, "1"); // attempt to sync rendering (helps performance)

    // Creating multiple windows for showing different sorting simultaniously
    //basically creting the window for each sort algo with it's name
    SDL_Window* win1 = SDL_CreateWindow("Bubble Sort",    500, 500, 0);
    SDL_Window* win2 = SDL_CreateWindow("Selection Sort", 500, 500, 0);
    SDL_Window* win3 = SDL_CreateWindow("Merge Sort",     500, 500, 0);
    SDL_Window* win4 = SDL_CreateWindow("Quick Sort",     500, 500, 0);
    SDL_Window* win5 = SDL_CreateWindow("Heap Sort",      500, 500, 0);
    if (!win1 || !win2 || !win3 || !win4 || !win5) {
        cerr << "SDL_CreateWindow failed: " << SDL_GetError() << "\n";
        if (win1) SDL_DestroyWindow(win1);
        if (win2) SDL_DestroyWindow(win2);
        if (win3) SDL_DestroyWindow(win3);
        if (win4) SDL_DestroyWindow(win4);
        if (win5) SDL_DestroyWindow(win5);
        SDL_Quit();
        return 1;
    }

    // each window has its own renderer (
    //for simultaneous rendering
    SDL_Renderer* ren1 = SDL_CreateRenderer(win1, nullptr);
    SDL_Renderer* ren2 = SDL_CreateRenderer(win2, nullptr);
    SDL_Renderer* ren3 = SDL_CreateRenderer(win3, nullptr);
    SDL_Renderer* ren4 = SDL_CreateRenderer(win4, nullptr);
    SDL_Renderer* ren5 = SDL_CreateRenderer(win5, nullptr);
    if (!ren1 || !ren2 || !ren3 || !ren4 || !ren5) {
        cerr << "SDL_CreateRenderer failed: " << SDL_GetError() << "\n";
        if (ren1) SDL_DestroyRenderer(ren1);
        if (ren2) SDL_DestroyRenderer(ren2);
        if (ren3) SDL_DestroyRenderer(ren3);
        if (ren4) SDL_DestroyRenderer(ren4);
        if (ren5) SDL_DestroyRenderer(ren5);
        SDL_DestroyWindow(win1);
        SDL_DestroyWindow(win2);
        SDL_DestroyWindow(win3);
        SDL_DestroyWindow(win4);
        SDL_DestroyWindow(win5);
        SDL_Quit();
        return 1;
    }

    SDL_SetRenderScale(ren1, 5.0f, 5.0f); // scaling bars bigger (so visible clearly)
    SDL_SetRenderScale(ren2, 5.0f, 5.0f);
    SDL_SetRenderScale(ren3, 5.0f, 5.0f);
    SDL_SetRenderScale(ren4, 5.0f, 5.0f);
    SDL_SetRenderScale(ren5, 5.0f, 5.0f);

    vector<int> original(W); // random array// using the random library and the basic cpp stl here noting else
    random_device rd;
    uniform_int_distribution<int> dist(1, H - 1);
    for (int i = 0; i < W; i++) original[i] = dist(rd); // fill values

    vector<int> vBubble    = original;
    vector<int> vSelection = original;
    vector<int> vMerge     = original;
    vector<int> vQuick     = original;
    vector<int> vHeap      = original;

    // run all sorting algo in parallel threads
    thread t1(bubble_sort,    vBubble,    ren1);
    thread t2(selection_sort, vSelection, ren2);
    thread t3(merge_sort,     vMerge,     ren3);
    thread t4(quick_sort,     vQuick,     ren4);
    thread t5(heap_sort,      vHeap,      ren5);

    SDL_Event e;
    bool running = true;
    while (running) {
        while (SDL_PollEvent(&e)) { // event loop
            if (e.type == SDL_EVENT_QUIT ||
                e.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED) {
                running = false;
                gQuit.store(true); // signal threads to exit
                break;
            }
            if (e.type == SDL_EVENT_KEY_DOWN && e.key.key == SDLK_ESCAPE) {
                running = false;
                gQuit.store(true);
                break;
            }
        }
        SDL_Delay(10); // avoid busy loop
    }

    // Wait for all threads to finish
    if (t1.joinable()) t1.join();
    if (t2.joinable()) t2.join();
    if (t3.joinable()) t3.join();
    if (t4.joinable()) t4.join();
    if (t5.joinable()) t5.join();

    SDL_DestroyRenderer(ren1);
    SDL_DestroyRenderer(ren2);
    SDL_DestroyRenderer(ren3);
    SDL_DestroyRenderer(ren4);
    SDL_DestroyRenderer(ren5);
    SDL_DestroyWindow(win1);
    SDL_DestroyWindow(win2);
    SDL_DestroyWindow(win3);
    SDL_DestroyWindow(win4);
    SDL_DestroyWindow(win5);
    SDL_Quit();
    return 0;
}
