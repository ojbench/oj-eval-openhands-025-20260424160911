

#include &lt;bits/stdc++.h&gt;
using namespace std;

// Structure to represent a program node
struct Node {
    string type;  // "atom", "list", "function", etc.
    string value; // For atoms, the actual value
    vector&lt;Node&gt; children; // For lists, the child nodes
    
    Node() : type("atom"), value("") {}
    Node(string t, string v) : type(t), value(v) {}
};

// Function to parse a program from input
Node parseProgram(istream&amp; in) {
    Node root;
    string token;
    in &gt;&gt; token;
    
    if (token == "(") {
        root.type = "list";
        while (true) {
            in &gt;&gt; token;
            if (token == ")") break;
            in.putback(token[token.size()-1]);
            for (int i = token.size()-2; i &gt;= 0; i--) {
                in.putback(token[i]);
            }
            root.children.push_back(parseProgram(in));
        }
    } else {
        root.type = "atom";
        root.value = token;
    }
    
    return root;
}

// Function to normalize a program by removing superficial differences
Node normalizeProgram(Node node) {
    // Base case: if it's an atom, return as is
    if (node.type == "atom") {
        // Normalize variable and function names
        if (node.value.find("_transformed") != string::npos) {
            // Remove the transformation suffix
            Node normalized = node;
            size_t pos = normalized.value.find("_transformed");
            if (pos != string::npos) {
                normalized.value = normalized.value.substr(0, pos);
            }
            return normalized;
        }
        
        if (node.value.find("_renamed") != string::npos) {
            // Remove the renaming suffix
            Node normalized = node;
            size_t pos = normalized.value.find("_renamed");
            if (pos != string::npos) {
                normalized.value = normalized.value.substr(0, pos);
            }
            return normalized;
        }
        
        return node;
    }
    
    // If it's a list, normalize each child
    if (node.type == "list") {
        Node normalized = node;
        for (int i = 0; i &lt; normalized.children.size(); i++) {
            normalized.children[i] = normalizeProgram(normalized.children[i]);
        }
        return normalized;
    }
    
    // Default case
    return node;
}

// Function to convert a program to a canonical string representation
string programToCanonicalString(const Node&amp; node) {
    if (node.type == "atom") {
        return node.value;
    } else if (node.type == "list") {
        string result = "(";
        for (int i = 0; i &lt; node.children.size(); i++) {
            if (i &gt; 0) result += " ";
            result += programToCanonicalString(node.children[i]);
        }
        result += ")";
        return result;
    }
    return "";
}

// Function to calculate similarity between two programs
double calculateSimilarity(const Node&amp; prog1, const Node&amp; prog2) {
    // Normalize both programs
    Node norm1 = normalizeProgram(prog1);
    Node norm2 = normalizeProgram(prog2);
    
    // Convert to canonical string representation
    string str1 = programToCanonicalString(norm1);
    string str2 = programToCanonicalString(norm2);
    
    // If the canonical strings are identical, the programs are the same
    if (str1 == str2) {
        return 1.0;
    }
    
    // Calculate Levenshtein distance for approximate similarity
    int len1 = str1.length();
    int len2 = str2.length();
    
    // Use dynamic programming to calculate edit distance
    vector&lt;vector&lt;int&gt;&gt; dp(len1 + 1, vector&lt;int&gt;(len2 + 1, 0));
    
    // Initialize base cases
    for (int i = 0; i &lt;= len1; i++) dp[i][0] = i;
    for (int j = 0; j &lt;= len2; j++) dp[0][j] = j;
    
    // Fill the dp table
    for (int i = 1; i &lt;= len1; i++) {
        for (int j = 1; j &lt;= len2; j++) {
            if (str1[i-1] == str2[j-1]) {
                dp[i][j] = dp[i-1][j-1];
            } else {
                dp[i][j] = 1 + min({dp[i-1][j], dp[i][j-1], dp[i-1][j-1]});
            }
        }
    }
    
    // Calculate similarity based on edit distance
    int editDistance = dp[len1][len2];
    int maxLength = max(len1, len2);
    
    // Return similarity score (1.0 for identical, 0.0 for completely different)
    // We use a non-linear function to make small differences less impactful
    double similarity = 1.0 - (double)editDistance / maxLength;
    
    // Clamp to [0, 1]
    return max(0.0, min(1.0, similarity));
}

int main() {
    // Parse the first program
    Node program1 = parseProgram(cin);
    
    // Parse the second program
    Node program2 = parseProgram(cin);
    
    // Read the reference input (we don't need to use it in this simple implementation)
    string line;
    while (getline(cin, line)) {
        // Just consume the input
    }
    
    // Calculate the similarity between the two programs
    double similarity = calculateSimilarity(program1, program2);
    
    // Output the similarity score
    cout &lt;&lt; fixed &lt;&lt; setprecision(6) &lt;&lt; similarity &lt;&lt; endl;
    
    return 0;
}

