#include <iostream>;
template <typename T>
class SinglyLinkedList {
    
    public:
        SinglyLinkedList() : head(nullptr){}

        /*
            Node 是用 new 配置的，記憶體會被分配到 heap（堆區）
            C++ 不會自動釋放 heap 記憶體，你必須使用 delete 手動釋放。
            就會造成 記憶體洩漏（memory leak）
        */ 
        ~SinglyLinkedList(){
            Node* now = head;
            while(now){
                Node* next = now->getNext();
                delete now;
                now = next;
            }
        }
        class Node{
            private:
                T data;
                Node* next;

                // 強調節點的逐一建立與封裝式連接
                // 先建立節點本體，然後再用 setNext() 這個私有方法把它們串起來。
                /*
                    Node<T>* n1 = new Node<int>(10);
                    Node<T>* n2 = new Node<int>(20);
                    n1->setNext(n2);  // 利用提供的方法串起來
                */
                void setNext(Node* nextNode) {
                    next = nextNode;
                }
            public:
                /* 這個不好
                1. 沒有使用「初始化列表」而是用 this-> 指派
                    這會多呼叫一次複製建構子，在效能上比較差。

                    // C++ 編譯器會先呼叫「預設建構子」來初始化
                    T data;
                    // 然後再執行「複製指派運算子（operator=）」來賦值
                    this->data = data;  

                    // 指標型別會預設為不定（可能是 garbage），然後再被賦值
                    Node* next;
                    // 賦值動作
                    this->next = next; 

                2.  缺少 const T& 傳參數
                    你寫的是 T data，代表傳值（會複製一次）
                    如果 T 是 int、char 這種 primitive type 問題不大，
                    但如果是 std::string 或 std::vector 這類大型物件，就浪費效能
                */
                Node(T data, Node* next){
                    this->data = data;
                    this->next = next;
                }
                // 應該用這個改進上面的
                Node(const T& value, Node* next): data(value), next(next){}
                // 無參數建構子
                Node() : data(), next(nullptr) {}
                // 單參數建構子            
                Node(const T &value) : data(value), next(nullptr) {}
                void set(const T &value) { data = value; }

                // 這種設計叫做 overload on constness（以 const 區分函式重載），是 C++ 的常見寫法。
                // 若物件是 const，只能呼叫 const 函式
                const T& get() const { return data; }
                // 若物件非 const，會優先選擇非 const 函式，允許修改
                T& get() { return data; }
                Node *getNext() const { return next; }
            };

            // 宣告這個成員函式本身是 const（不能改物件的內部狀態）
            /*
                const SinglyLinkedList<int> list;
                Node<int>* p = list.getHead();   // 這樣是合法的，因為 getHead() 不會修改 list
                但如果你沒加 const，那這樣寫會 編譯錯誤，因為你呼叫的是一個非 const 的函式。
            */
        Node* getHead() const {return head};

        // 放這裡！你只能選一種：
        // 【1】禁止拷貝：
            // SinglyLinkedList(const SinglyLinkedList& other) = delete;
            // SinglyLinkedList& operator=(const SinglyLinkedList& other) = delete;

        // 【2】或是實作深拷貝（如果要支援複製的話）：
        // 用來建立新的物件，從 other 複製一份來初始化 this
        SinglyLinkedList(const SinglyLinkedList& other) : head(nullptr) {
            Node* now = other.head;
            Node* prev = nullptr;

            while (now) {
                Node* newNode = new Node(now->get());  // 拷貝 data，next 設為 nullptr
                if (!head) {
                    head = newNode;
                } else {
                    prev->setNext(newNode);
                }
                prev = newNode;
                now = now->getNext();
            }
        }

        // 把 existing 的物件內容清空後，再變成 other 的內容
        // 先釋放舊資料，再建立新資料
        // 利用運算符=重載
        SinglyLinkedList& operator=(const SinglyLinkedList& other) {
            // 自我指派保護 : 如果Other就是自己那就回傳自己
            if (this == &other) return *this; 

            // 清除原本的節點
            Node* now = head;
            while (now) {
                Node* next = now->getNext();
                delete now;
                now = next;
            }
            head = nullptr;

            // 深拷貝新的節點
            Node* src = other.head;
            Node* prev = nullptr;

            while (src) {
                Node* newNode = new Node(src->get());
                if (!head) {
                    head = newNode;
                } else {
                    prev->setNext(newNode);
                }
                prev = newNode;
                src = src->getNext();
            }

            return *this;
        }

        // insert
        void insert(const T& value){
            if(head == nullptr){
                head = new Node(value);
            }else{
                Node* newNode = new Node(value);
                newNode->setNext(head);
                head = newNode;
            }
        }

        // remove
        void remove(Node* t){
            if(head == nullptr || t == nullptr){
                return;
            }
            Node* now = head;
            if(now == t){
                Node* temp = head;
                head = head->getNext();
                delete temp;
                return;
            }
            
            while(now != nullptr && now->getNext() != t){
                now = now->getNext();
            }

            if(now->getNext() == t){
                Node* temp = now->getNext();
                now->setNext(temp->getNext());
                delete temp;
            }

        }

        // Reverse
        void reverse() {
            Node* p = head;
            Node* r = nullptr;
            Node* q = nullptr;
            while(p != nullptr){
                r = q;
                q = p;
                p = p->getNext();
                q->setNext(r); 
            }
            head = q;
        }

        //Find / search.
        Node* find(const T& value) const{
            Node* p = head;
            while(p){
                if(p->get() == value){
                    return p;
                }
                p = p->next;
            }
            return nullptr;
        }

        // Size
        int size() const{
            int count = 0;
            Node* p = head;
            while(p){
                count++;
                p = p->next;
            }
            return count;
        }
    private:
        Node* head;
};


