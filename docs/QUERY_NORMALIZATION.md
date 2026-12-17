# Query Normalization Contract

Document and query tokenization share the same ASCII tokenizer. Every non-alphanumeric byte is a delimiter; ASCII letters are lowercased and empty tokens are discarded. QueryProcessor applies AND semantics to distinct normalized terms.

| Input | Normalized tokens |
|---|---|
| Search | search |
| alpha-beta | alpha, beta |
| alpha/beta | alpha, beta |
| !!! | none |
| C++17 | c, 17 |

InvertedIndex::addDocument expects pretokenized input; SearchEngine::addTextDocument applies the tokenizer to raw text. No Unicode-aware segmentation, stemming or lemmatization is provided.
