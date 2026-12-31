
class Solution {
    struct Node {
        int val, priority, sz;
        Node *left, *right;

        Node(int v) {
            val = v;
            priority = rand();
            sz = 1;
            left = right = nullptr;
        }
    };

    int size(Node* t) {
        return t ? t->sz : 0;
    }

    void update(Node* t) {
        if (t)
            t->sz = 1 + size(t->left) + size(t->right);
    }

    Node* merge(Node* a, Node* b) {
        if (!a) return b;
        if (!b) return a;

        if (a->priority > b->priority) {
            a->right = merge(a->right, b);
            update(a);
            return a;
        }

        b->left = merge(a, b->left);
        update(b);
        return b;
    }

    void split(Node* t, int k, Node*& a, Node*& b) {
        if (!t) {
            a = b = nullptr;
            return;
        }

        if (size(t->left) >= k) {
            split(t->left, k, a, t->left);
            b = t;
            update(b);
        } else {
            split(t->right, k - size(t->left) - 1,
                  t->right, b);
            a = t;
            update(a);
        }
    }

    void inorder(Node* t, vector<int>& ans) {
        if (!t) return;

        inorder(t->left, ans);
        ans.push_back(t->val);
        inorder(t->right, ans);
    }

  public:
    vector<int> rotation(int n) {
        Node* root = nullptr;

        for (int k = n; k >= 1; k--) {
            Node* node = new Node(k);

            int len = n - k + 1;
            int r = k % len;

            if (r == 0) {
                root = merge(node, root);
            } else {
                Node *a, *b;

                split(root, len - 1 - r, a, b);

                root = merge(merge(b, node), a);
            }
        }

        vector<int> ans;
        inorder(root, ans);

        return ans;
    }
};
