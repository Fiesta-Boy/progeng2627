#include <iostream>
#include <vector>
#include <string>

void find_words(
    const std::vector<std::string>& grid, 
    const std::vector<std::string>& words,
    std::vector<std::string>& solution,
    std::vector<std::string>& not_found
);

void fill_vector(int nrows, int ncols, std::vector<std::string>& v);

void insert_word_horizontally(
    int cur_row, 
    int cur_col,
    const std::string& word,
    std::vector<std::string>& horizontal_solution
);

void search_horizontally(
    int cur_row, 
    int cur_col,
    int ncols,
    const std::vector<std::string>& grid, 
    const std::vector<std::string>& words,
    std::vector<std::string>& not_found,
    std::vector<std::string>& horizontal_solution
);

void insert_word_vertically(
    int cur_row, 
    int cur_col,
    const std::string& word,
    std::vector<std::string>& vertical_solution
);

std::string extract_vertical_word(int cur_row, int cur_col, int len, const std::vector<std::string>& grid);

void search_vertically(
    int cur_row, 
    int cur_col,
    int nrows,
    const std::vector<std::string>& grid, 
    const std::vector<std::string>& words,
    std::vector<std::string>& not_found,
    std::vector<std::string>& vertical_solution
);

void merge_solutions(
    int nrows,
    int ncols,
    std::vector<std::string>& horizontal_solution,
    std::vector<std::string>& vertical_solution, 
    std::vector<std::string>& solution
);

int main(){

    std::vector<std::string> grid = {
        "xappleg",
        "dzeazkg",
        "zwazzbx",
        "dxnqzoy",
        "qyueytp",
        "pythtyg"
    };

    std::vector<std::string> words = {"peanut", "bot", "mango", "apple", "cinnamon"};
    std::vector<std::string> solution;
    std::vector<std::string> not_found;

    find_words(grid, words, solution, not_found); 

    std::vector<std::string> expected_solution = {
        "#apple#",
        "##e####",
        "##a##b#",
        "##n##o#",
        "##u##t#",
        "##t####"
    };

    std::vector<std::string> expected_not_found = {"mango", "cinnamon"};

    if( (solution == expected_solution) && (not_found == expected_not_found) ){
        std::cout << "test passed" << std::endl;
    }
    else{
        std::cout << "test failed" << std::endl;
    }

    std::cout << "solution:" << std::endl;
    for(int i = 0; i < solution.size(); i++){
        std::cout << solution[i] << std::endl;
    }

    std::cout << "not found:" << std::endl;
    for(int i = 0; i < not_found.size(); i++){
        std::cout << not_found[i] << std::endl;
    }

}

    // plan:
    // solve horizontally, solve vertically -> merge solutions;
void find_words(
    const std::vector<std::string>& grid, 
    const std::vector<std::string>& words,
    std::vector<std::string>& solution,
    std::vector<std::string>& not_found
) {
    std::vector<std::string> horizontal_solution;
    std::vector<std::string> vertical_solution;

    int nrows = grid.size();
    int ncols = grid[0].size();

    not_found = words;
    
    fill_vector(nrows, ncols, horizontal_solution);
    fill_vector(nrows, ncols, vertical_solution);

    for (int row = 0; row < nrows; row++) {
        for (int col = 0; col < ncols; col++) {
            if (horizontal_solution[row][col] == '#') {
                search_horizontally(row, col, ncols, grid, words, not_found, horizontal_solution);
            }
        }
    }

    for (int row = 0; row < nrows; row++) {
        for (int col = 0; col < ncols; col++) {
            if (vertical_solution[row][col] == '#') {
                search_vertically(row, col, nrows, grid, words, not_found, vertical_solution);
            }
        }
    }

    merge_solutions(nrows, ncols, horizontal_solution, vertical_solution, solution);
}

void fill_vector(int nrows, int ncols, std::vector<std::string>& v) {
    std::string row_string;
    for (int col = 0; col < ncols; col++) {
        row_string.push_back('#');
    }
    for (int row = 0; row < nrows; row++) {
        v.push_back(row_string);
    }
}

void insert_word_horizontally(
    int cur_row, 
    int cur_col,
    const std::string& word,
    std::vector<std::string>& horizontal_solution
) {
    int word_length = word.size();
    for (int i = 0; i < word_length; i++) {
        horizontal_solution[cur_row][cur_col + i] = word[i];
    }
}

void search_horizontally(
    int cur_row, 
    int cur_col,
    int ncols,
    const std::vector<std::string>& grid, 
    const std::vector<std::string>& words,
    std::vector<std::string>& not_found,
    std::vector<std::string>& horizontal_solution
) {
    for (std::string word : words) {
        int last_index = cur_col;
        for (last_index; last_index <= ncols; last_index++) {
            int diff = last_index - cur_col;
            if (grid[cur_row].substr(cur_col, diff) == word) {
                insert_word_horizontally(cur_row, cur_col, word, horizontal_solution);
                std::erase(not_found, word);
                return;
            }
        }
    }
}

void insert_word_vertically(
    int cur_row, 
    int cur_col,
    const std::string& word,
    std::vector<std::string>& vertical_solution
) {
    int word_length = word.size();
    for (int i = 0; i < word_length; i++) {
        vertical_solution[cur_row + i][cur_col] = word[i];
    }
}

std::string extract_vertical_word(int cur_row, int cur_col, int len, const std::vector<std::string>& grid) {
    std::string vertical_word;
    for (int i = 0; i < len; i++) {
        vertical_word.push_back(grid[cur_row + i][cur_col]);
    }
    return vertical_word;
}

void search_vertically(
    int cur_row, 
    int cur_col,
    int nrows,
    const std::vector<std::string>& grid, 
    const std::vector<std::string>& words,
    std::vector<std::string>& not_found,
    std::vector<std::string>& vertical_solution
) {
    for (std::string word : words) {
        for (int last_index = cur_row; last_index <= nrows; last_index++) {
            int diff = last_index - cur_row;
            std::string cur_word = extract_vertical_word(cur_row, cur_col, diff, grid);
            if (cur_word == word) {
                insert_word_vertically(cur_row, cur_col, word, vertical_solution);
                std::erase(not_found, word);
                return;
            }
        }
    }
}

void merge_solutions(
    int nrows,
    int ncols,
    std::vector<std::string>& horizontal_solution,
    std::vector<std::string>& vertical_solution, 
    std::vector<std::string>& solution
) {
    solution = horizontal_solution;
    for (int row = 0; row < nrows; row++) {
        for (int col = 0; col < ncols; col++) {
            if (vertical_solution[row][col] != '#') {
                solution[row][col] = vertical_solution[row][col];
            }
        }
    }
}