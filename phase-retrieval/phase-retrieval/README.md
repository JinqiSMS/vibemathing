# 复高斯相位恢复中随机初始化的交替投影法

2026 年 12 月 22 日研究稿。建议先读 paper.pdf 第 1 页的定理 1 和推论 1，再读第 2 页的相关工作。稿件尚未经正式同行评审，文献对照也不构成首创性认定。

## 文件

| 文件 | 内容 |
| --- | --- |
| paper.pdf | 中文论文，含中英文摘要、相关工作、完整证明、附录与参考文献 |
| paper.tex | 论文的 XeLaTeX 源码，UTF-8 编码 |
| references.bib | 9 条参考文献记录，包含两份采用不同编号的 Waldspurger 文稿 |
| paper.bbl | 由 BibTeX 生成的参考文献，可在不重新运行 BibTeX 时使用 |
| conjecture.pdf、conjecture.tex | 单独排版的原猜想及源码 |
| Makefile | 重新编译论文和原猜想的命令 |

## 阅读说明

论文讨论固定非零信号、无噪声复高斯测量、球面均匀随机初值，以及每轮复用完整测量矩阵的交替投影法。定理 1 先对矩阵给出概率界，再对初值给出几乎处处收敛的结论。推论 1 给出原猜想中的联合概率。完整局部收缩估计见附录 A。文中没有给出所需迭代次数的统一上界或最佳采样常数。

第 2 节区分了全量、循环分批和重采样三种更新方式。Waldspurger 的猜想在 [长版](https://arxiv.org/pdf/1609.03088) 中编号为 5.1，在 [短版预印本](https://arxiv.org/pdf/1612.04330v2) 中编号为 4.1。Zhang 的同矩阵结果按 [正式发表版定理 1](https://par.nsf.gov/servlets/purl/10184359) 引用。论文末尾的 DOI 及原文链接可点击。

## 重新编译

在本目录使用包含 XeLaTeX、BibTeX、Latin Modern 及常用宏包的 TeX Live 环境。中文字体优先使用 Noto Serif CJK SC 和 Noto Sans CJK SC，缺少 Noto Serif CJK SC 时使用 TeX Live 的 Fandol 字体。不同字体可能使分页略有变化。阅读 PDF 无需安装这些工具。

安装 GNU Make 时，运行 `make` 即可。也可依次执行下列命令。

```sh
xelatex -halt-on-error paper.tex
bibtex paper
xelatex -halt-on-error paper.tex
xelatex -halt-on-error paper.tex
xelatex -halt-on-error conjecture.tex
```

保留随包的 paper.bbl 且未改动文献条目及引用顺序时，论文可直接用 XeLaTeX 连续编译两次。修改文献后请按以上完整顺序重新编译。
