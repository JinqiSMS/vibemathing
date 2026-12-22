# 小初始化下深线性网络的逐秩学习

中文研究手稿 · 2026 年 12 月 22 日 · 未署名，未经同行评审

建议先读 `paper/rank_paper.pdf` 第 1 至 3 页。第 1 页列出三项贡献，第 2 页对照相关工作，第 3 页给出原问题的量词和主定理。PDF 书签可直接跳转到各节。

## 文件目录

| 路径 | 内容 |
| --- | --- |
| `paper/rank_paper.pdf` | 15 页主论文，含中英文摘要、相关工作、定理与证明、反例和结论 |
| `paper/rank_paper.tex` | 主论文的完整 XeLaTeX 源码 |
| `paper/references.bib` | 14 条参考文献及链接，供修改或迁移使用 |
| `notes/rank_proof.pdf` 和 `notes/rank_proof.tex` | 10 页独立正面证明，含时间尺度与满秩过渡 |
| `notes/jacot_counterexample.pdf` 和 `notes/jacot_counterexample.tex` | 2 页独立反例，附原猜想量词说明 |
| `original/rank_learning.pdf` | 原始 8 页附件，按原文件保留 |
| `verification/check_counterexample.py` | 用 SymPy 精确验算反例中的代数等式 |

## 结论和证明位置

1. **逐秩访问。** 第 3 节定理 1 和第 4 至 11 节的证明对应原题。深度与方阵阶数均至少为 3，目标可逆且奇异值互异。每个缩放参数使用同一组初始矩阵。几乎处处的结论适用于任意联合分布有密度的初值，包括题设的独立高斯初值。对于固定的正初始化尺度，访问截断解不要求在该时刻精确降秩。
2. **升秩后的剩余方向。** 第 7 节给出局部微分满射性，第 9、10 节将剩余初值传递到下一阶段。这里需要在各层上控制比初始化尺度更小的误差。仅有乘积的极限不足以启动下一轮归纳。
3. **时间尺度与最后一段。** 第 12 节推论 1 给出所构造访问时刻的缩放极限。第 13 节推论 2 补上秩从 d−1 增到 d 的过渡，说明各段可以共用同一组隐藏层正交基，并证明对每个充分小的固定初始化尺度，最终损失趋于零。平移后的路径收敛在每个固定紧时间窗上成立。
4. **一般凸损失的反例。** 第 14 节定理 2 使用三阶矩阵上的强凸二次损失。任意以零参数为负时间极限的非恒定连接，其终点对应的乘积都是第一坐标投影的 1/14 倍。终点在宽度一模型中已经是鞍点。该损失含不同对角元间的耦合项，与定理 1 的全观测 Frobenius 平方损失有别。

## 如何理解 Jacot 等人的猜想 3

参见 [Jacot 等，arXiv:2106.15933v2](https://arxiv.org/abs/2106.15933v2) 引言第 2 页和第 5.2 节。主论文将终点为全局极小点或趋于无穷远的要求称为“完整连接链”。反例排除了这种解释，也排除了至少两段且要求中间点在相应宽度下局部最优的连接链。若允许仅一段，并完全取消终点要求，原文限于 k < K 的两项要求会落空。论文没有把后一种字面解读列为已被推翻的命题。

## 编译与验算

三份 TeX 文件均为自包含的 UTF-8 文档。它们根据原证明及后续推导重新整理，章节与公式编号各自独立。原附件没有改动。建议使用带中文支持的 TeX Live 和 XeLaTeX，优先使用 Noto Serif CJK SC 与 Noto Sans CJK SC，找不到指定宋体时会尝试 Fandol 字体。

在解压得到的 RankLearning 目录运行以下命令。每份文档需编译两遍以解析交叉引用。

```sh
cd paper
xelatex -halt-on-error rank_paper.tex
xelatex -halt-on-error rank_paper.tex
cd ../notes
xelatex -halt-on-error rank_proof.tex
xelatex -halt-on-error rank_proof.tex
xelatex -halt-on-error jacot_counterexample.tex
xelatex -halt-on-error jacot_counterexample.tex
```

各文档的参考文献已内嵌在源文件末尾，不需运行 BibTeX。修改 `references.bib` 不会自动更改内嵌列表。

在 RankLearning 目录中使用已安装 SymPy 的 Python 3 环境运行下列命令。

```sh
python3 verification/check_counterexample.py
```

脚本检查 Hessian 正定性、矩阵梯度、两个投影恒等式化简、宽度一临界性和两条扰动曲线的损失变化，已用 SymPy 1.14.0 测试。脚本只验算代数步骤。轨道分类、极限和几乎处处的论证见正文。

文献对照以明确的模型、假设和结论为依据。手稿未主张文献优先权。
