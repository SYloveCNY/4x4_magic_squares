#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// 存储所有找到的幻方解
vector<vector<vector<int>>> solutions;

// 检查矩阵是否为有效的4阶幻方
bool is_valid_solution(const vector<vector<int>>& matrix) {
    // 检查列和
    for (int col = 0; col < 4; ++col) {
        int sum = 0;
        for (int row = 0; row < 4; ++row) {
            sum += matrix[row][col];
        }
        if (sum != 34) return false;
    }
    
    // 检查主对角线（从左上到右下）
    int diag1 = 0;
    for (int i = 0; i < 4; ++i) {
        diag1 += matrix[i][i];
    }
    if (diag1 != 34) return false;
    
    // 检查副对角线（从右上到左下）
    int diag2 = 0;
    for (int i = 0; i < 4; ++i) {
        diag2 += matrix[i][3 - i];
    }
    if (diag2 != 34) return false;
    
    return true;
}

// 回溯算法生成幻方
void backtrack(int i, int j, vector<int>& available_nums, vector<vector<int>>& matrix) {
    // 如果矩阵已填满，检查是否为有效解
    if (i == 4) {
        if (is_valid_solution(matrix)) {
            solutions.push_back(matrix);
        }
        return;
    }
    
    // 计算下一个要填充的位置
    int next_i = (j < 3) ? i : i + 1;
    int next_j = (j < 3) ? j + 1 : 0;
    
    // 尝试所有可用数字
    for (int idx = 0; idx < available_nums.size(); ++idx) {
        int num = available_nums[idx];
        // 放置当前数字
        matrix[i][j] = num;
        
        // 剩余可用数字（排除当前选择的数字）
        vector<int> remaining_nums;
        for (int k = 0; k < available_nums.size(); ++k) {
            if (k != idx) {
                remaining_nums.push_back(available_nums[k]);
            }
        }
        
        // 行剪枝：检查当前行剩余位置能否满足和为34
        int current_row_sum = 0;
        for (int k = 0; k <= j; ++k) {
            current_row_sum += matrix[i][k];
        }
        int remaining_row_pos = 3 - j;  // 当前行剩余的位置数
        int required_row_sum = 34 - current_row_sum;  // 剩余位置需要的和
        
        bool row_valid = true;
        if (remaining_row_pos > 0) {
            if (remaining_nums.size() < remaining_row_pos) {
                row_valid = false;
            } else {
                vector<int> sorted_remaining = remaining_nums;
                sort(sorted_remaining.begin(), sorted_remaining.end());
                
                // 最小可能和与最大可能和
                int min_possible = 0, max_possible = 0;
                for (int k = 0; k < remaining_row_pos; ++k) {
                    min_possible += sorted_remaining[k];
                    max_possible += sorted_remaining[sorted_remaining.size() - 1 - k];
                }
                
                if (required_row_sum < min_possible || required_row_sum > max_possible) {
                    row_valid = false;
                }
            }
        }
        
        if (!row_valid) {
            matrix[i][j] = 0;  // 回溯
            continue;
        }
        
        // 列剪枝：检查当前列剩余位置能否满足和为34
        int current_col_sum = 0;
        for (int k = 0; k <= i; ++k) {
            current_col_sum += matrix[k][j];
        }
        int remaining_col_pos = 3 - i;  // 当前列剩余的位置数
        int required_col_sum = 34 - current_col_sum;  // 剩余位置需要的和
        
        bool col_valid = true;
        if (remaining_col_pos > 0) {
            if (remaining_nums.size() < remaining_col_pos) {
                col_valid = false;
            } else {
                vector<int> sorted_remaining = remaining_nums;
                sort(sorted_remaining.begin(), sorted_remaining.end());
                
                int min_possible_col = 0, max_possible_col = 0;
                for (int k = 0; k < remaining_col_pos; ++k) {
                    min_possible_col += sorted_remaining[k];
                    max_possible_col += sorted_remaining[sorted_remaining.size() - 1 - k];
                }
                
                if (required_col_sum < min_possible_col || required_col_sum > max_possible_col) {
                    col_valid = false;
                }
            }
        }
        
        if (!col_valid) {
            matrix[i][j] = 0;  // 回溯
            continue;
        }
        
        // 主对角线剪枝（仅当当前位置在主对角线上）
        bool diag1_valid = true;
        if (i == j) {
            int current_diag1_sum = 0;
            for (int k = 0; k <= i; ++k) {
                current_diag1_sum += matrix[k][k];
            }
            int remaining_diag1_pos = 3 - i;
            int required_diag1_sum = 34 - current_diag1_sum;
            
            if (remaining_diag1_pos > 0) {
                if (remaining_nums.size() < remaining_diag1_pos) {
                    diag1_valid = false;
                } else {
                    vector<int> sorted_remaining = remaining_nums;
                    sort(sorted_remaining.begin(), sorted_remaining.end());
                    
                    int min_d1 = 0, max_d1 = 0;
                    for (int k = 0; k < remaining_diag1_pos; ++k) {
                        min_d1 += sorted_remaining[k];
                        max_d1 += sorted_remaining[sorted_remaining.size() - 1 - k];
                    }
                    
                    if (required_diag1_sum < min_d1 || required_diag1_sum > max_d1) {
                        diag1_valid = false;
                    }
                }
            }
        }
        
        if (!diag1_valid) {
            matrix[i][j] = 0;  // 回溯
            continue;
        }
        
        // 副对角线剪枝（仅当当前位置在副对角线上）
        bool diag2_valid = true;
        if (i + j == 3) {
            int current_diag2_sum = 0;
            for (int k = 0; k <= i; ++k) {
                current_diag2_sum += matrix[k][3 - k];
            }
            int remaining_diag2_pos = 3 - i;
            int required_diag2_sum = 34 - current_diag2_sum;
            
            if (remaining_diag2_pos > 0) {
                if (remaining_nums.size() < remaining_diag2_pos) {
                    diag2_valid = false;
                } else {
                    vector<int> sorted_remaining = remaining_nums;
                    sort(sorted_remaining.begin(), sorted_remaining.end());
                    
                    int min_d2 = 0, max_d2 = 0;
                    for (int k = 0; k < remaining_diag2_pos; ++k) {
                        min_d2 += sorted_remaining[k];
                        max_d2 += sorted_remaining[sorted_remaining.size() - 1 - k];
                    }
                    
                    if (required_diag2_sum < min_d2 || required_diag2_sum > max_d2) {
                        diag2_valid = false;
                    }
                }
            }
        }
        
        if (!diag2_valid) {
            matrix[i][j] = 0;  // 回溯
            continue;
        }
        
        // 继续填充下一个位置
        backtrack(next_i, next_j, remaining_nums, matrix);
        
        // 回溯：移除当前数字
        matrix[i][j] = 0;
    }
}

int main() {
    // 初始化矩阵和可用数字
    vector<vector<int>> initial_matrix(4, vector<int>(4, 0));
    vector<int> initial_available;
    for (int i = 1; i <= 16; ++i) {
        initial_available.push_back(i);
    }
    
    // 开始回溯搜索
    backtrack(0, 0, initial_available, initial_matrix);
    
    // 输出结果
    cout << "共找到 " << solutions.size() << " 个4阶幻方解：" << endl;
    for (int idx = 0; idx < solutions.size(); ++idx) {
        cout << "\n解 " << idx + 1 << ":" << endl;
        for (const auto& row : solutions[idx]) {
            for (int num : row) {
                cout << num << "\t";
            }
            cout << endl;
        }
    }
    
    return 0;
}
    
