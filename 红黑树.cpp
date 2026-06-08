#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 节点颜色
typedef enum { RED, BLACK } Color;

// 学生信息节点
typedef struct Node {
	int id;
	char name[50];
	char major[50];
	Color color;
	struct Node *left;
	struct Node *right;
	struct Node *parent;
} Node;

Node *root = NULL;

// 创建新节点（默认红色）
Node* createNode(int id06, char *name06, char *major06) {
	Node *newNode06 = (Node*)malloc(sizeof(Node));
	newNode06->id = id06;
	strcpy(newNode06->name, name06);
	strcpy(newNode06->major, major06);
	newNode06->color = RED;       // 新插入节点为红色
	newNode06->left = NULL;
	newNode06->right = NULL;
	newNode06->parent = NULL;
	return newNode06;
}

// 左旋
void leftRotate49(Node **root49, Node *x49) {
	Node *y49 = x49->right;         // y 为 x 的右孩子
	x49->right = y49->left;         // 将 y 的左子树变为 x 的右子树
	if (y49->left != NULL)
		y49->left->parent = x49;
	y49->parent = x49->parent;      // 更新 y 的父节点
	if (x49->parent == NULL)
		*root49 = y49;
	else if (x49 == x49->parent->left)
		x49->parent->left = y49;
	else
		x49->parent->right = y49;
	y49->left = x49;                // 将 x 变为 y 的左孩子
	x49->parent = y49;
}

// 右旋
void rightRotate49(Node **root49, Node *y49) {
	Node *x49 = y49->left;          // x 为 y 的左孩子
	y49->left = x49->right;         // 将 x 的右子树变为 y 的左子树
	if (x49->right != NULL)
		x49->right->parent = y49;
	x49->parent = y49->parent;      // 更新 x 的父节点
	if (y49->parent == NULL)
		*root49 = x49;
	else if (y49 == y49->parent->left)
		y49->parent->left = x49;
	else
		y49->parent->right = x49;
	x49->right = y49;               // 将 y 变为 x 的右孩子
	y49->parent = x49;
}

// 插入修复
void insertFixup49(Node **root49, Node *z49) {
	while (z49->parent != NULL && z49->parent->color == RED) {
		if (z49->parent == z49->parent->parent->left) {
			Node *y49 = z49->parent->parent->right; // 叔节点
			/*      G(黑)
			       /  \
			P(红)    U(红)
			   \
			    Z(红)
			        G(红)
			       /  \
			P(黑)    U(黑)
			   \
			    Z(红)*/
			if (y49 != NULL && y49->color == RED) {
				// 情况1：叔节点为红色
				z49->parent->color = BLACK;
				y49->color = BLACK;
				z49->parent->parent->color = RED;
				z49 = z49->parent->parent;
			} else {
				/*		G(黑)
				       /  \
				P(红)    U(黑/空)
				   \
				    Z(红)
						G(黑)
				       /  \
				Z(红)    U(黑/空)
				   /
				P(红)*/
				if (z49 == z49->parent->right) {
					// 情况2：z 是右孩子，z左旋
					z49 = z49->parent;
					leftRotate49(root49, z49);
				}
				/*       P(黑)
				       /  \
				Z(红)    G(红)
				           \
				            U(黑/空)*/
				// 情况3：z 是左孩子，z右旋
				z49->parent->color = BLACK;
				z49->parent->parent->color = RED;
				rightRotate49(root49, z49->parent->parent);
			}
		} else {
			// 对称情况：父节点是祖父的右孩子
			Node *y49 = z49->parent->parent->left; // 叔节点
			if (y49 != NULL && y49->color == RED) {
				z49->parent->color = BLACK;
				y49->color = BLACK;
				z49->parent->parent->color = RED;
				z49 = z49->parent->parent;
			} else {
				if (z49 == z49->parent->left) {
					z49 = z49->parent;
					rightRotate49(root49, z49);
				}
				z49->parent->color = BLACK;
				z49->parent->parent->color = RED;
				leftRotate49(root49, z49->parent->parent);
			}
		}
	}
	(*root49)->color = BLACK; // 根节点始终为黑色
}

// 插入节点
void insert(Node **root49, int id49, char *name49, char *major49) {
	Node *z49 = createNode(id49, name49, major49);
	Node *y49 = NULL;//记录父节点
	Node *x49 = *root49;//从根节点遍历找插入位置
	// 寻找插入位置
	while (x49 != NULL) {//不是叶子结点
		y49 = x49;//更新父节点
		if (z49->id < x49->id)// 新id小 → 走左子树
			x49 = x49->left;
		else if (z49->id > x49->id)// 新id大 → 走右子树
			x49 = x49->right;
		else {
			// 学号重复，释放新节点并返回
			printf("学号 %d 已存在，插入失败！\n", id49);
			free(z49);
			return;
		}
	}
	z49->parent = y49;//新节点父亲为y
	if (y49 == NULL)
		*root49 = z49;          // 树为空
	else if (z49->id < y49->id)
		y49->left = z49;// z是y的左孩子
	else
		y49->right = z49;// z是y的右孩子
	// 插入后修复
	insertFixup49(root49, z49);
}

// 查找节点（不输出路径）
Node* search(Node *root49, int id49) {
	Node *cur49 = root49;
	while (cur49 != NULL) {
		if (id49 == cur49->id)
			return cur49;
		else if (id49 < cur49->id)
			cur49 = cur49->left;
		else
			cur49 = cur49->right;
	}
	return NULL;
}

// 查找节点并输出比较路径
Node* searchWithPath49(Node *root49, int id49) {
	Node *cur49 = root49;
	printf("查找路径：");
	while (cur49 != NULL) {
		printf("%d ", cur49->id);
		if (id49 == cur49->id) {
			printf("\n找到学号 %d\n", id49);
			return cur49;
		} else if (id49 < cur49->id)
			cur49 = cur49->left;
		else
			cur49 = cur49->right;
	}
	printf("（未找到）\n");
	return NULL;
}

// 获取最小值节点
Node* minimum49(Node *x49) {
	while (x49->left != NULL)
		x49 = x49->left;
	return x49;
}

//  transplant49：用 v 替换 u
void transplant49(Node **root49, Node *u49, Node *v49) {
	if (u49->parent == NULL)
		*root49 = v49;
	else if (u49 == u49->parent->left)
		u49->parent->left = v49;
	else
		u49->parent->right = v49;
	if (v49 != NULL)
		v49->parent = u49->parent;
}

// 删除修复
void deleteFixup49(Node **root49, Node *x49) {
	while (x49 != *root49 && (x49 == NULL || x49->color == BLACK)) {
		if (x49 == x49->parent->left) {
			Node *w49 = x49->parent->right; // 兄弟节点
			if (w49 != NULL && w49->color == RED) {
				// 情况1：兄弟为红色，变色 + 左旋，把红兄弟转成黑兄弟
				/*        g(B)
				       /    \
				    p(B)     u(B)  ← 叔叔
				   /    \
				x(DB)   w(R)  ← 兄弟红
				       /  \
				    wl(B) wr(B) ← 侄子*/
				w49->color = BLACK;
				x49->parent->color = RED;
				leftRotate49(root49, x49->parent);//变成黑兄弟的情况
				w49 = x49->parent->right;
			}
			if (w49 == NULL) {
				// 兄弟为空，视为黑色，直接上移
				x49 = x49->parent;
				continue;
			}
			if ((w49->left == NULL || w49->left->color == BLACK) &&
			    (w49->right == NULL || w49->right->color == BLACK)) {
				// 情况2：兄弟的两个孩子都是黑色，兄弟染红 + 双黑上移
				/*        g(B)
				       /    \
				    p(R)     u(B)  ← 叔叔
				   /    \
				x(DB)   w(B)  ← 兄弟黑
				       /  \
				    wl(B) wr(B) ← 侄子全黑*/
				w49->color = RED;
				x49 = x49->parent;
			} else {
				if (w49->right == NULL || w49->right->color == BLACK) {
					// 情况3：兄弟的右孩子是黑色，左孩子是红色，右旋兄弟，把 LR 转成 RR
					/*        g(B)
					       /    \
					    p(B)     u(R)  ← 叔叔
					   /    \
					x(DB)   w(B)  ← 兄弟黑
					       /
					    wl(R)     ← 左侄子红*/
					if (w49->left != NULL)
						w49->left->color = BLACK;
					w49->color = RED;
					rightRotate49(root49, w49);
					w49 = x49->parent->right;//更新兄弟
				}
				// 情况4：兄弟的右孩子是红色，变色 + 左旋父，消除双黑
				/*        g(B)
				       /    \
				    p(B)     u(B)  ← 叔叔
				   /    \
				x(DB)   w(B)  ← 兄弟黑
				           \
				            wr(R) ← 右侄子红*/
				w49->color = x49->parent->color;
				x49->parent->color = BLACK;
				if (w49->right != NULL)
					w49->right->color = BLACK;
				leftRotate49(root49, x49->parent);
				x49 = *root49; // 结束循环
			}
		} else {
			// 对称情况：x49 是右孩子
			Node *w49 = x49->parent->left;
			if (w49 != NULL && w49->color == RED) {
				w49->color = BLACK;
				x49->parent->color = RED;
				rightRotate49(root49, x49->parent);
				w49 = x49->parent->left;
			}
			if (w49 == NULL) {
				x49 = x49->parent;
				continue;
			}
			if ((w49->left == NULL || w49->left->color == BLACK) &&
			    (w49->right == NULL || w49->right->color == BLACK)) {
				w49->color = RED;
				x49 = x49->parent;
			} else {
				if (w49->left == NULL || w49->left->color == BLACK) {
					if (w49->right != NULL)
						w49->right->color = BLACK;
					w49->color = RED;
					leftRotate49(root49, w49);
					w49 = x49->parent->left;
				}
				w49->color = x49->parent->color;
				x49->parent->color = BLACK;
				if (w49->left != NULL)
					w49->left->color = BLACK;
				rightRotate49(root49, x49->parent);
				x49 = *root49;
			}
		}
	}
	if (x49 != NULL)
		x49->color = BLACK;
}

// 删除节点
void deleteNode(Node **root49, int id49) {
	Node *z49 = search(*root49, id49);//要删的节点
	if (z49 == NULL) {
		printf("学号 %d 不存在，删除失败！\n", id49);
		return;
	}

	Node *y49 = z49;//真正从树上摘走的节点
	Node *x49;//双黑
	Color y_original_color49 = y49->color;

	if (z49->left == NULL) {
		// 只有右孩子或无孩子
		x49 = z49->right;
		transplant49(root49, z49, z49->right);//用z49的右孩子直接顶替z49
	} else if (z49->right == NULL) {
		// 只有左孩子
		x49 = z49->left;
		transplant49(root49, z49, z49->left);
	} else {
		// 有两个孩子，找后继
		y49 = minimum49(z49->right);
		y_original_color49 = y49->color;
		x49 = y49->right;
		//y 是 z 的直接右孩子
		if (y49->parent == z49) {
			if (x49 != NULL) x49->parent = y49;//如果 x49 是有效节点：就让 x49 认 y49 做新父亲。如果 x49 是空：什么都不做，避免非法内存访问
		}
		//y 不是 z 的直接右孩子
		else {
			transplant49(root49, y49, y49->right);//先让 y 的右孩子上位顶替 y，再把 z 的右子树转接给 y，最后补全父指针
			y49->right = z49->right;
			y49->right->parent = y49;
		}
		transplant49(root49, z49, y49);
		y49->left = z49->left;
		y49->left->parent = y49;
		y49->color = z49->color;
	}

	if (y_original_color49 == BLACK) {
		// 如果删除的节点是黑色，需要修复
		deleteFixup49(root49, x49);
	}

	free(z49);
	printf("学号 %d 删除成功！\n", id49);
}
//
//
// 中序遍历（递增,左根右）
void inorder(Node *root06) {
	if (root06 == NULL) return;
	inorder(root06->left);
	printf("%d\t%s\t%s\t%s\n", root06->id, root06->name, root06->major,
	       root06->color == RED ? "红" : "黑");
	inorder(root06->right);
}

// 逆中序遍历（递减）
void inorderDesc(Node *root06) {
	if (root06 == NULL) return;
	inorderDesc(root06->right);
	printf("%d\t%s\t%s\n", root06->id, root06->name, root06->major);
	inorderDesc(root06->left);
}

// 计算ASL辅助函数
void computeASLHelper(Node *root06, int depth06, int *succSum06, int *succCnt06,
                      int *failSum06, int *failCnt06) {
	if (root06 == NULL) {
		// 外部节点（失败节点）
		(*failSum06) += depth06;   // 比较次数 = 深度（depth06深度+1）
		(*failCnt06)++;
		return;
	}
	// 成功节点：比较次数 = depth06 + 1
	(*succSum06) += depth06 + 1;
	(*succCnt06)++;
	// 递归左右子树，深度+1
	computeASLHelper(root06->left, depth06 + 1, succSum06, succCnt06, failSum06, failCnt06);
	computeASLHelper(root06->right, depth06 + 1, succSum06, succCnt06, failSum06, failCnt06);
}

// 计算并输出平均查找长度
void computeASL(Node *root06) {
	if (root06 == NULL) {
		printf("树为空，无法计算ASL。\n");
		return;
	}
	int succSum06 = 0, succCnt06 = 0, failSum06 = 0, failCnt06 = 0;
	computeASLHelper(root06, 0, &succSum06, &succCnt06, &failSum06, &failCnt06);
	double succASL06 = (double)succSum06 / succCnt06;
	double failASL06 = (double)failSum06 / failCnt06;
	printf("成功平均查找长度 (ASL_succ) = %.2f\n", succASL06);
	printf("失败平均查找长度 (ASL_fail) = %.2f\n", failASL06);
}

// 释放整棵树
void freeTree(Node *root06) {
	if (root06 == NULL) return;
	freeTree(root06->left);
	freeTree(root06->right);
	free(root06);
}

// 从文件读取数据构建树
void readFromFile06() {
	char filename06[100];
	printf("请输入文件名：");
	scanf("%s", filename06);
	FILE *fp06 = fopen(filename06, "r");
	if (fp06 == NULL) {
		printf("文件打开失败！\n");
		return;
	}
	// 清空当前树
	freeTree(root);
	root = NULL;

	int id06;
	char name06[50], major06[50];
	while (fscanf(fp06, "%d %s %s", &id06, name06, major06) == 3) {
		insert(&root, id06, name06, major06);
	}
	fclose(fp06);
	printf("数据读取完毕，红黑树已构建。\n");
}

// 菜单显示
void menu06() {
	printf("\n========== 红黑树学生管理系统 ==========\n");
	printf("1. 从文件读入学生数据\n");
	printf("2. 显示红黑树（中序）\n");
	printf("3. 计算成功和失败的平均查找长度\n");
	printf("4. 按学号递减次序输出数据\n");
	printf("5. 检索学生（输出比较路径）\n");
	printf("6. 插入学生\n");
	printf("7. 删除学生\n");
	printf("0. 退出\n");
	printf("请选择操作：");
}

int main() {
	int choice06;
	int id06;
	char name06[50], major06[50];
	Node *result06;

	while (1) {
		menu06();
		scanf("%d", &choice06);
		getchar(); // 吸收换行符

		switch (choice06) {
			case 1:
				readFromFile06();
				break;
			//打印
			case 2:
				if (root == NULL) {
					printf("树为空！\n");
				} else {
					printf("学号\t姓名\t专业\t颜色\n");
					inorder(root);
				}
				break;
			case 3:
				computeASL(root);
				break;
			case 4:
				if (root == NULL) {
					printf("树为空！\n");
				} else {
					printf("学号\t姓名\t专业\n");
					inorderDesc(root);
				}
				break;
			case 5:
				printf("请输入要检索的学号：");
				scanf("%d", &id06);
				result06 = searchWithPath49(root, id06);
				if (result06 != NULL) {
					printf("姓名：%s，专业：%s\n", result06->name, result06->major);
				}
				break;
			case 6:
				printf("请输入学号、姓名、专业（用空格分隔）：");
				scanf("%d %s %s", &id06, name06, major06);
				insert(&root, id06, name06, major06);
				printf("插入成功！\n");
				break;
			case 7:
				printf("请输入要删除的学号：");
				scanf("%d", &id06);
				deleteNode(&root, id06);
				break;
			case 0:
				freeTree(root);//释放所有 malloc 开辟的动态内存
				printf("程序退出。\n");
				return 0;
			default:
				printf("无效选项，请重新输入。\n");
		}
	}
	return 0;
}
