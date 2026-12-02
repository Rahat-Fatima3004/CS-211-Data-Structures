#pragma once
template <typename T>
class Set
{

	template <typename U>
	struct node {
		U val;
		node<U>* parent;
		node<U>* left;
		node<U>* right;
		//constructor
		node(node<U>* p = nullptr,
			node<U>* l = nullptr,
			node<U>* r = nullptr) {
			parent = p;
			left = l;
			right = r;
		}
	};
	node<T>* H;
	int n;
public:
	//constructor
	Set() {
		H = new node<T>();
		H->parent = H;
		H->left = H;
		H->right = H;
		n = 0;
	}
	//assignment operator
	Set& operator=(const Set<T>& other)
	{
		if (other.H->parent == other.H)//if the set is empty
		{
			H = new node<T>(H, H, H);

		}
		else
		{
			node<T>* ptr = H->parent; //start from the root node of the other set
			H = new node<T>(H, H, H);//create a new header node because the set is not empty
			while (ptr != H) //while the current node is not the header node
			{
				insert(ptr->val); //insert the value of the current node into the new set
				if (ptr->left != H) //if the left child is not the header node
				{
					ptr = ptr->left; //move to the left child
				}
				else if (ptr->right != H) //if the right child is not the header node
				{
					ptr = ptr->right; //move to the right child
				}
				else //if both children are the header node
				{
					while (ptr->parent != H && (ptr->parent->right == ptr || ptr->parent->right == H)) //while the parent is not the header node and the current node is the right child or the right child is the header node
					{
						ptr = ptr->parent; //move to the parent
					}
					if (ptr->parent == H) //if the parent is the header node
					{
						break; //exit the loop
					}
					else //if the parent is not the header node and the current node is not the right child and the right child is not the header node
					{
						ptr = ptr->parent->right; //move to the right child of the parent
					}
				}
			}
		}
	}




			//insert function
			void insert(const T & x) {
				if (H->parent == H) //if the set is empty
				{
					node<T>* newNode = new node<T>(H, H, H);
					newNode->val = x;
					H->parent = newNode;
					H->left = newNode;
					H->right = newNode;
					n++;
				}
				else
				{
					node<T>* ptr = H->parent;
					node<T>* temp = new node<T>();
					temp->val = x;

					while (true) {

						if (x < ptr->val) {
							if (ptr->left == H) {
								ptr = ptr->left;
							}
							else
							{
								ptr->left = temp;
								n++;
								if (H->left->val > x)
								{
									H->left = temp;
								}
								break;
							}
						}
						else
						{
							if (ptr->right == H) {
								ptr = ptr->right;
							}
							else {
								ptr->right = temp;
								n++;
								if (H->right->val < x)
								{
									H->right = temp;
								}
								break;
							}
						}

					}
				}


			}
			//erase function
			void erase(const T & x) {
				if (H->parent == H) //if the set is empty
				{
					return;
				}
				else
				{
					node<T>* ptr = H->parent; //start from the root node
					while (ptr != H)          //while the current node is not the header node
					{
						if (x < ptr->val)     //if the value to be deleted is less than the current node's value
						{
							ptr = ptr->left;  //move to the left child
						}
						else if (x > ptr->val) //if the value to be deleted is greater than the current node's value
						{
							ptr = ptr->right; //move to the right child
						}
						else                  //if the value to be deleted is equal to the current node's value
						{
							break;           //exit the loop
						}
						//ptr is now the node to be deleted or H if the value was not found
						if (ptr == H) //if the value was not found
						{
							return; //exit the function
						}
						else
						{
							//node to be deleted has no children
							if (ptr->left == H && ptr->right == H) {
								if (ptr->parent->left == ptr) {
									ptr->parent->left = H;
								}
								else {
									ptr->parent->right = H;
								}
								delete ptr;
								n--;
							}
							//node to be deleted has one child
							else if (ptr->left == H || ptr->right == H) {
								node<T>* child = nullptr;
								if (ptr->left != H) {
									 child = ptr->left; //if the left child is not H, then the child is the left child
								}
								else {
									 child = ptr->right; //if the right child is not H, then the child is the right child
								}
								if (ptr->parent->left == ptr)    //if the node to be deleted is the left child of its parent
								{
									ptr->parent->left = child;
								}
								else {                            //if the node to be deleted is the right child of its parent
									ptr->parent->right = child;
								}
								child->parent = ptr->parent;
								delete ptr;
								n--;
							}
							//node to be deleted has two children
							else {
								node<T>* successor = ptr->right; //find the successor of the node to be deleted
								while (successor->left != H) {
									successor = successor->left;
								}
								ptr->val = successor->val; //copy the value of the successor to the node to be deleted
								if (successor->parent->left == successor) {
									successor->parent->left = successor->right;
								}
								else {
									successor->parent->right = successor->right;
								}
								if (successor->right != H) {
									successor->right->parent = successor->parent;
								}
								delete successor;
								n--;
							}
						}
					}
				}
			}















		
	
};
