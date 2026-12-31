# 多人近似纳什均衡的系数 2

**先读 [23 页中文讲义](Guide.zh.pdf)**。查看英文原稿时，请完整解压后打开 [离线阅读目录](index.html)。目录按主题列出 16 个入口，每页底部有直接依赖和反向引用。全部 202 份记录均可按编号检索。

## 结论与阅读顺序

用 \(s(x)=m(1-\operatorname{Reg}(x))\) 区分逼近 2、在个别实例上超过 2 和获得统一常数增益。固定 \(c>2\) 的一般算法在本项目最后一个检查点仍未解决。这里整理已有算法、证明与条件归约。

| 讲义页码 | 结果及适用范围 | 英文记录 |
|---|---|---|
| 2–6 | 统一标记更新，\(m\ge64\) 时最大遗憾至多 \(1-2/m+64/m^2\)。含取整、投影和位复杂度的完整证明 | [固定精度原稿](reading/c03b542762b2f5df.html) |
| 7–10 | 对 \(m\ge101\) 给出 \(1-2/m+(10/17)^m\) 的完整证明，允许单动作玩家 | [指数误差算法](reading/1bcbf0a2129ca552.html) |
| 11 | 对 \(m\ge2^{512}\)，系数至少 \(2-(10^{18}/m)^m+10^{-12}\mathcal C\)。中文部分为导读，长证明及依赖在原稿中 | [主结论](reading/54b014536b921f75.html) · [转移](reading/ac048d91ed5c3f34.html) · [证书](reading/82e9a36bd1db2b7e.html) |
| 12–18 | 最大遗憾突破 2、平均遗憾突破 2 和三元竞赛图搜索的算法存在性等价。给出双向证明与常数换算 | [竞赛图归约](reading/638275a869c50ecf.html) · [指定分布与最后一步](reading/0777f73533f2b28e.html) |
| 19 | 七人对称博弈完整表上的最佳回应损失搜索，与竞赛图搜索等价 | [全局最佳回应](reading/19b9462832b127c2.html) |
| 20–21 | 七人二元博弈的一次前缀观察，等价目标为四次对数，已有多项式保证为 25/6 次对数 | [正向](reading/d9560483ed309b31.html) · [反向](reading/c3bf6b6d7b3fa821.html) · [现有界](reading/439548572d27a3bb.html) |
| 22 | 特定正则图构造上严格超过 1/1568 或 1/784 均为充分条件。两者按不同抽样方式计分 | [固定阈值](reading/fa0564220a82d367.html) · [另一族图](reading/3e510d7891a0c6fa.html) |
| 23 | 逐点总收益至多二的等价问题，及排除特定 13 型的可解子类 | [总收益上界](reading/00b6a6eb161a6c3e.html) · [有序情形](reading/f040cacd409161aa.html) |

## 材料与来源

- [原题 PDF](original/problem.pdf)、[题面 TeX](original/problem.tex)、[竞赛图问题中文表述](original/3-tournament.zh.md)和[英文版](original/3-tournament.pdf)在 original 目录内。[停机前的结论摘录](original/checkpoint-verdict.md)取自 multiplayer_approx_nash_2612310007.md 的开头至 Verdict 末尾。
- [中文讲义源文件](source/ane.tex)由本次整理撰写。算法 A 在固定精度原稿上增补方向取整和统一位长分析。平均遗憾的证明用总收益论证，七人完整表部分给出直接构造。其他章节对长构造明确标出引用位置。PDF 已嵌入字体。重新编译可在 source 目录用 Tectonic，或用 XeLaTeX 编译两遍。若系统不同，请先把文件头的三个 Noto CJK 字体路径和集合索引改为本机对应值。
- proofs 目录保留英文 Markdown 原件。文件名是项目记录编号。[记录索引](proofs/records.json)提供每份原件的 SHA-256、前置记录、反向引用和原稿列出的外部参考资料。所选记录在项目中均有内部 correct 记录。打包过程核对了原件和依赖，未对全部长证明进行外部独立复审或形式化验证。
- reading 目录是上述原件的静态阅读版，使用 KaTeX 预转换为 MathML，无需联网或运行脚本。建议用支持 MathML 的现代浏览器。如个别公式排版因浏览器不同而变化，请以同编号 Markdown 原稿为准。
- [Python 参考实现与示例](code/README.md)只覆盖算法 A。测试记录见 [checks/tests.txt](checks/tests.txt)。[SHA256SUMS](SHA256SUMS)包含除其自身以外全部文件的校验值。

项目为 Pharos 的 multiplayer_approx_nash。整理使用 2026 年 12 月 31 日停机前保存的研究材料。
