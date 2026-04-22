//-----------------------------------------------------------------------------
// Dictionary.cpp
// Binary Search Tree implementation of the Dictionary ADT
//-----------------------------------------------------------------------------

#include "Dictionary.h"
#include <stdexcept>
#include <string>

using namespace std;

// Node constructor
Dictionary::Node::Node(keyType k, valType v){
   key = k;
   val = v;
   parent = nullptr;
   left = nullptr;
   right = nullptr;
}

// Constructor
Dictionary::Dictionary(){
   nil = new Node("", 0);
   nil->parent = nil;
   nil->left = nil;
   nil->right = nil;
   root = nil;
   current = nil;
   num_pairs = 0;
}

// Copy constructor
Dictionary::Dictionary(const Dictionary& D){
   nil = new Node("", 0);
   nil->parent = nil;
   nil->left = nil;
   nil->right = nil;
   root = nil;
   current = nil;
   num_pairs = 0;
   preOrderCopy(D.root, D.nil);
}

// Destructor
Dictionary::~Dictionary(){
   clear();
   delete nil;
}

// size()
int Dictionary::size() const{
   return num_pairs;
}

// contains()
bool Dictionary::contains(keyType k) const{
   return search(root, k) != nil;
}

// getValue()
valType& Dictionary::getValue(keyType k) const{
   Node* N = search(root, k);
   if(N == nil){
      throw logic_error("Dictionary: getValue(): key \"" + k + "\" does not exist");
   }
   return N->val;
}

// hasCurrent()
bool Dictionary::hasCurrent() const{
   return current != nil;
}

// currentKey()
keyType Dictionary::currentKey() const{
   if(!hasCurrent()){
      throw logic_error("Dictionary: currentKey(): current undefined");
   }
   return current->key;
}

// currentVal()
valType& Dictionary::currentVal() const{
   if(!hasCurrent()){
      throw logic_error("Dictionary: currentVal(): current undefined");
   }
   return current->val;
}

// clear()
void Dictionary::clear(){
   postOrderDelete(root);
   root = nil;
   current = nil;
   num_pairs = 0;
}

// setValue()
void Dictionary::setValue(keyType k, valType v){
   Node* y = nil;
   Node* x = root;

   while(x != nil){
      y = x;
      if(k == x->key){
         x->val = v;
         return;
      }else if(k < x->key){
         x = x->left;
      }else{
         x = x->right;
      }
   }

   Node* z = new Node(k, v);
   z->left = nil;
   z->right = nil;
   z->parent = y;

   if(y == nil){
      root = z;
   }else if(k < y->key){
      y->left = z;
   }else{
      y->right = z;
   }

   num_pairs++;
}

// remove()
void Dictionary::remove(keyType k){
   Node* z = search(root, k);
   if(z == nil){
      throw logic_error("Dictionary: remove(): key \"" + k + "\" does not exist");
   }

   if(current == z){
      current = nil;
   }

   Node* y;

   // case 1: no left child
   if(z->left == nil){
      if(z->parent == nil){
         root = z->right;
      }else if(z == z->parent->left){
         z->parent->left = z->right;
      }else{
         z->parent->right = z->right;
      }

      if(z->right != nil){
         z->right->parent = z->parent;
      }
   }

   // case 2: no right child
   else if(z->right == nil){
      if(z->parent == nil){
         root = z->left;
      }else if(z == z->parent->left){
         z->parent->left = z->left;
      }else{
         z->parent->right = z->left;
      }

      if(z->left != nil){
         z->left->parent = z->parent;
      }
   }

   // case 3: two children
   else{
      y = findMin(z->right);

      if(y->parent != z){
         if(y == y->parent->left){
            y->parent->left = y->right;
         }else{
            y->parent->right = y->right;
         }

         if(y->right != nil){
            y->right->parent = y->parent;
         }

         y->right = z->right;
         y->right->parent = y;
      }

      if(z->parent == nil){
         root = y;
      }else if(z == z->parent->left){
         z->parent->left = y;
      }else{
         z->parent->right = y;
      }

      y->parent = z->parent;
      y->left = z->left;
      y->left->parent = y;
   }

   delete z;
   num_pairs--;
}

// begin()
void Dictionary::begin(){
   if(num_pairs > 0){
      current = findMin(root);
   }
}

// end()
void Dictionary::end(){
   if(num_pairs > 0){
      current = findMax(root);
   }
}

// next()
void Dictionary::next(){
   if(!hasCurrent()){
      throw logic_error("Dictionary: next(): current undefined");
   }
   current = findNext(current);
}

// prev()
void Dictionary::prev(){
   if(!hasCurrent()){
      throw logic_error("Dictionary: prev(): current undefined");
   }
   current = findPrev(current);
}

// to_string()
string Dictionary::to_string() const{
   string s;
   inOrderString(s, root);
   return s;
}

// pre_string()
string Dictionary::pre_string() const{
   string s;
   preOrderString(s, root);
   return s;
}

// equals()
bool Dictionary::equals(const Dictionary& D) const{
   return to_string() == D.to_string();
}

// inOrderString()
void Dictionary::inOrderString(string& s, Node* R) const{
   if(R != nil){
      inOrderString(s, R->left);
      s += R->key + " : " + std::to_string(R->val) + "\n";
      inOrderString(s, R->right);
   }
}

// preOrderString()
void Dictionary::preOrderString(string& s, Node* R) const{
   if(R != nil){
      s += R->key + "\n";
      preOrderString(s, R->left);
      preOrderString(s, R->right);
   }
}

// preOrderCopy()
void Dictionary::preOrderCopy(Node* R, Node* N){
   if(R != N){
      setValue(R->key, R->val);
      preOrderCopy(R->left, N);
      preOrderCopy(R->right, N);
   }
}

// postOrderDelete()
void Dictionary::postOrderDelete(Node* R){
   if(R != nil){
      postOrderDelete(R->left);
      postOrderDelete(R->right);
      delete R;
   }
}

// search()
Dictionary::Node* Dictionary::search(Node* R, keyType k) const{
   if(R == nil || k == R->key){
      return R;
   }
   if(k < R->key){
      return search(R->left, k);
   }
   return search(R->right, k);
}

// findMin()
Dictionary::Node* Dictionary::findMin(Node* R){
   while(R != nil && R->left != nil){
      R = R->left;
   }
   return R;
}

// findMax()
Dictionary::Node* Dictionary::findMax(Node* R){
   while(R != nil && R->right != nil){
      R = R->right;
   }
   return R;
}

// findNext()
Dictionary::Node* Dictionary::findNext(Node* N){
   if(N == nil){
      return nil;
   }
   if(N->right != nil){
      return findMin(N->right);
   }
   Node* y = N->parent;
   while(y != nil && N == y->right){
      N = y;
      y = y->parent;
   }
   return y;
}

// findPrev()
Dictionary::Node* Dictionary::findPrev(Node* N){
   if(N == nil){
      return nil;
   }
   if(N->left != nil){
      return findMax(N->left);
   }
   Node* y = N->parent;
   while(y != nil && N == y->left){
      N = y;
      y = y->parent;
   }
   return y;
}

// operator<<()
ostream& operator<<(ostream& stream, Dictionary& D){
   return stream << D.to_string();
}

// operator==()
bool operator==(const Dictionary& A, const Dictionary& B){
   return A.equals(B);
}

// operator=()
Dictionary& Dictionary::operator=(const Dictionary& D){
   if(this != &D){
      clear();
      preOrderCopy(D.root, D.nil);
   }
   return *this;
}