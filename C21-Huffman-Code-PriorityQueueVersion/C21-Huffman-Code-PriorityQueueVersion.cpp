#include <map>
#include <queue>
#include <vector>
#include <string>
#include <cctype>
#include <iomanip>
#include <iostream>
using namespace std;

// --------------------------------------------------------------------
struct Node
{
	int	    frequency	= 0;		// relative weight
	string  symbol		= "";		// symbol to be encoded
	string  bitCode		= "";		// will store node's binary code
	bool	isleft		= true;		// true when node is left child
	Node*	leftChild	= nullptr;	// pointer to left child
	Node*	rightChild	= nullptr;	// pointer to right child
	Node*	parent		= nullptr;	// pointer to the parent node

	Node(int freqValue, const string& symValue)
		: frequency(freqValue), symbol(symValue) {}

	~Node()
	{
		cout << " +++ Deleting " << symbol << endl;
	}

	// Nodes are linked by pointers; copying one would duplicate its links.
	// delete (C++ 11) will inhibit shallow copying (assigning) operations. 
	Node(const Node&) = delete;
	Node& operator=(const Node&) = delete;

	friend ostream& operator<< (ostream& sout, const Node& n) {
		sout << " Node["
			<< "   left:  " << setw(6) << (n.leftChild == nullptr ? "null" : n.leftChild->symbol)
			<< ",  right: " << setw(6) << (n.rightChild == nullptr ? "null" : n.rightChild->symbol)
			<< ",  parent:" << setw(6) << (n.parent == nullptr ? "null" : n.parent->symbol)
			<< ",  isLeft:" << (n.isleft ? " T" : " F")
			<< ",  freq:  " << setw(3) << n.frequency
			<< ",  symbol:" << n.symbol
			<< "]";
		return sout;
	}
};

// ---------------------------------------------------------------------------
// std::priority_queue is a MAX-heap: top() is the element that compares
// largest. Using ">" reverses the order, so top() is the LOWEST frequency
// (a min-heap). Pointers need a custom comparator.
struct CompareFrequency
{
	bool operator()(const Node* a, const Node* b) const {
		return (a->frequency > b->frequency);
	}
};

// while traversing in preorder mark each node. A left branch is marked with "0"
// and a right branch is marked with "1"
void preorderLabeling(Node* p)
{
	if (p == nullptr) return;
	if (p->parent != nullptr) {
		if (p->isleft)
			p->bitCode = p->parent->bitCode + "0";
		else
			p->bitCode = p->parent->bitCode + "1";
	}
	//show the code of single characters
	if (p->symbol.size() == 1)
		cout << " " << p->symbol << "\t" << p->bitCode << endl;
	preorderLabeling(p->leftChild);
	preorderLabeling(p->rightChild);
}

//	free memory
void destroyTree(Node* p)
{
	//removing using postorder sequence
	if (p == nullptr) return;
	destroyTree(p->leftChild);
	destroyTree(p->rightChild);
	delete p;
}

// -------------------------------------------------------------------------------------
// countFrequencies: counts how many times each character appears in text.
// Returns {frequency, symbol} pairs, ordered alphabetically by symbol.
// With ignoreCase = true, 'm' and 'M' are counted as the same symbol "M".
vector<pair<int, string>> countFrequencies(const string& text, bool ignoreCase = true)
{
	map<char, int> mapCounts;                  // key: character, value: count

	for (char ch : text) {
		if (ignoreCase)
			ch = (char)(toupper(ch));
		mapCounts[ch]++;                       // a new key starts at 0
	}

	vector<pair<int, string>> result;
	for (const auto& mapEntry : mapCounts)
		result.push_back({ mapEntry.second, string(1, mapEntry.first) });

	return result;
}


// ===================================================================================================
int main()
{
	// Plain text: "Mississippi"
	// vector<> contains {frequency,symbol} pairs
	// vector<pair<int, string>> v{ { 4, "I" },{ 1, "M" },{ 4, "S" },{ 2, "P" }, };

	//string text = "MISSISSIPPI";
	string text = "ABRACADABRA";
	vector<pair<int, string>> v = countFrequencies(text);
	cout << "Plain text [" << text << "]\n\n";

	// A priority_queue is a true min-heap here (see CompareFrequency).
	// Template arguments: element type, underlying container, comparator.
	priority_queue<Node*, vector<Node*>, CompareFrequency> pq;
	for (int i = v.size() - 1; i >= 0; i--) {
		//Make new nodes storing frequency and symbol
		Node* p = new Node(v[i].first, v[i].second);
		cout << *p << endl;          // a pq heap cannot be iterated, so show nodes here
		pq.push(p);
	}
	cout << endl;


	while (pq.size() > 1) {
		//obtain then remove the two smallest nodes (lowest frequencies)
		Node* n1 = pq.top(); pq.pop();
		Node* n2 = pq.top(); pq.pop();

		//create a new parent node combining the previous two nodes
		Node* pNew = new Node(n1->frequency + n2->frequency, n1->symbol + n2->symbol);

		//the two smallest nodes point to their new parent node (and vice versa)
		pNew->leftChild  = n1; n1->parent = pNew; n1->isleft = true;
		pNew->rightChild = n2; n2->parent = pNew; n2->isleft = false;

		//add the new combined node to the heap
		pq.push(pNew);
		cout << "\nParent Node  " << *pNew << endl
			<< " Left Child  " << *n1 << endl
			<< " Right Child " << *n2 << endl;

	}
	// The single node left in the heap is the root of the Huffman tree
	Node* root = pq.top();
	cout << "\nROOT \n" << *root << endl;
	cout << "\n\n Huffman Code \n";
	preorderLabeling(root);

	// No zombies -  must free memory
	destroyTree(root);
}
