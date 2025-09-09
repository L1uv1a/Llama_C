// #include <stdio.h>
// #include <string.h>
// #include <stdlib.h>
// #include <limits.h>
// #include "Tokenizer.h"

// #define MAX_TOKENS 20
// #define MAX_VOCAB_SIZE 9


// // Function to load a dummy BPE vocabulary with ranks
// void load_vocab(TokenIndex vocab[], int *vocab_size) {
//     // Vocabulary (token, rank)
//     vocab[0].str = "a"; vocab[0].id = 64;
//     vocab[1].str = "d"; vocab[1].id = 67;
//     vocab[2].str = "s"; vocab[2].id = 82;
//     vocab[3].str = "as"; vocab[3].id = 300;
//     vocab[4].str = "sd"; vocab[4].id = 13752;
//     vocab[5].str = "dd"; vocab[5].id = 634;
//     vocab[6].str = "da"; vocab[6].id = 3315;
//     vocab[7].str = "asd"; vocab[7].id = 80202;
//     vocab[8].str = "das"; vocab[8].id = 35989;
//     *vocab_size = 9;
// }

// // Function to split a string into individual characters
// void split_into_chars(const char *text, char tokens[][2], int *token_count) {
//     int len = strlen(text);
//     for (int i = 0; i < len; i++) {
//         tokens[i][0] = text[i];
//         tokens[i][1] = '\0';
//     }
//     *token_count = len;
// }

// // Function to find the rank of a pair in the vocabulary using binary search
// int str_lookup(char *str, TokenIndex *sorted_vocab, int vocab_size) {
//     TokenIndex tok = {.str = str};
//     TokenIndex *res = (TokenIndex*) bsearch(&tok, sorted_vocab, vocab_size, sizeof(TokenIndex), compare_tokens);
//     if (res == NULL) {
//         return -1;
//     } else {
//         return res->id;
//     }
// }


// // Function to perform Byte Pair Encoding
// void bpe_encode(const char *text, TokenIndex vocab[], int vocab_size, char tokens[][2], int *token_count) {
//     split_into_chars(text, tokens, token_count);

//     while (*token_count > 1) {
//         int min_rank = INT_MAX;
//         int merge_pos = -1;

//         // Find the pair with the lowest rank
//         for (int i = 0; i < *token_count - 1; i++) {
//             char pair[40];
//             snprintf(pair, sizeof(pair), "%s%s", tokens[i], tokens[i + 1]);
//             int rank = str_lookup(pair, vocab, vocab_size); // Use str_lookup for efficient lookup
//             if (rank != -1 && rank < min_rank) {
//                 min_rank = rank;
//                 merge_pos = i;
//             }
//         }

//         // If no valid pairs found, stop merging
//         if (min_rank == INT_MAX) break;

//         // Merge the pair with the lowest rank
//         snprintf(tokens[merge_pos], sizeof(tokens[merge_pos]), "%s%s", tokens[merge_pos], tokens[merge_pos + 1]);
//         // Shift the tokens array
//         for (int i = merge_pos + 1; i < *token_count - 1; i++) {
//             strcpy(tokens[i], tokens[i + 1]);
//         }
//         (*token_count)--;
//     }
// }

// // Function to print tokens and their ranks
// void print_tokens(char tokens[][2], int token_count, TokenIndex vocab[], int vocab_size) {
//     printf("Tokens: ");
//     for (int i = 0; i < token_count; i++) {
//         printf("%s ", tokens[i]);
//     }
//     printf("\n");

//     printf("Token Ranks: ");
//     for (int i = 0; i < token_count; i++) {
//         int rank = str_lookup(tokens[i], vocab, vocab_size);
//         printf("%d ", rank);
//     }
//     printf("\n");
// }

// // Main function
// int main() {
//     // Input text
//     const char *text = "asddas";

//     // Vocabulary and ranks
//     TokenIndex vocab[MAX_VOCAB_SIZE];
//     int vocab_size = 0;
//     load_vocab(vocab, &vocab_size);

//     // Sort the vocabulary by token string (if not already sorted)
//     qsort(vocab, vocab_size, sizeof(TokenIndex), compare_tokens);

//     // Perform encoding
//     char tokens[MAX_TOKENS][2];  // Assuming no more than 20 tokens
//     int token_count = 0;
//     bpe_encode(text, vocab, vocab_size, tokens, &token_count);

//     // Output results
//     print_tokens(tokens, token_count, vocab, vocab_size);

//     return 0;
// }
