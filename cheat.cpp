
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

// Function to print a program node
void printNode(const Node&amp; node) {
    if (node.type == "atom") {
        cout &lt;&lt; node.value;
    } else if (node.type == "list") {
        cout &lt;&lt; "(";
        for (int i = 0; i &lt; node.children.size(); i++) {
            if (i &gt; 0) cout &lt;&lt; " ";
            printNode(node.children[i]);
        }
        cout &lt;&lt; ")";
    }
}

// Function to transform a program to avoid detection
Node transformProgram(Node node) {
    // Base case: if it's an atom, return as is
    if (node.type == "atom") {
        return node;
    }
    
    // If it's a list, transform each child
    if (node.type == "list") {
        // Special handling for function definitions
        if (node.children.size() &gt; 0 &amp;&amp; node.children[0].value == "function") {
            // Create a new function with a different name
            Node transformed = node;
            // Add a random suffix to the function name to make it different
            if (transformed.children.size() &gt; 1 &amp;&amp; transformed.children[1].type == "list") {
                // This is a function with parameters
                if (transformed.children[1].children.size() &gt; 0) {
                    // Add a suffix to the function name
                    transformed.children[1].children[0].value += "_transformed";
                }
            } else if (transformed.children.size() &gt; 1) {
                // This is a function without parameters
                transformed.children[1].value += "_transformed";
            }
            
            // Transform the body of the function
            for (int i = 2; i &lt; transformed.children.size(); i++) {
                transformed.children[i] = transformProgram(transformed.children[i]);
            }
            
            return transformed;
        }
        
        // Special handling for variable assignments
        if (node.children.size() &gt; 0 &amp;&amp; node.children[0].value == "set") {
            Node transformed = node;
            // Add a suffix to the variable name to make it different
            if (transformed.children.size() &gt; 1) {
                transformed.children[1].value += "_renamed";
            }
            
            // Transform the value being assigned
            if (transformed.children.size() &gt; 2) {
                transformed.children[2] = transformProgram(transformed.children[2]);
            }
            
            return transformed;
        }
        
        // Special handling for array creation
        if (node.children.size() &gt; 0 &amp;&amp; node.children[0].value == "array.create") {
            Node transformed = node;
            // Transform the size parameter
            if (transformed.children.size() &gt; 1) {
                transformed.children[1] = transformProgram(transformed.children[1]);
            }
            
            return transformed;
        }
        
        // Special handling for array access
        if (node.children.size() &gt; 0 &amp;&amp; (node.children[0].value == "array.get" || node.children[0].value == "array.set")) {
            Node transformed = node;
            // Transform the array name
            if (transformed.children.size() &gt; 1) {
                transformed.children[1].value += "_renamed";
            }
            
            // Transform other parameters
            for (int i = 2; i &lt; transformed.children.size(); i++) {
                transformed.children[i] = transformProgram(transformed.children[i]);
            }
            
            return transformed;
        }
        
        // For any other list, transform all children
        Node transformed = node;
        for (int i = 0; i &lt; transformed.children.size(); i++) {
            transformed.children[i] = transformProgram(transformed.children[i]);
        }
        
        return transformed;
    }
    
    // Default case
    return node;
}

int main() {
    // Parse the input program
    Node program = parseProgram(cin);
    
    // Transform the program to avoid detection
    Node transformed = transformProgram(program);
    
    // Output the transformed program
    printNode(transformed);
    cout &lt;&lt; endl;
    
    return 0;
}
