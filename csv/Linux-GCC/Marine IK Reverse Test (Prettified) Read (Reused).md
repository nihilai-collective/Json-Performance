
----
### Marine IK Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2660.05 | 0.0644694 | 8903.45ms | 7351818 | 160 | 4.61996e+08 | 2.63576e+06 | 0.259699 | 1.88381 | 7.78122 | 1.36176 | 0.0106297 | 0.0547913 | 0.000553786 | 1(Win) | true |
| simdjson (reflection) | 2647.23 | 0.124386 | 8839.27ms | 7351818 | 160 | 1.73646e+09 | 2.64851e+06 | 0.127874 | 1.8859 | 8.30599 | 1.34337 | 0.00655853 | 0.0520192 | 0.00146311 | 2(Loss) | true |
| Jsonifier | 2454.44 | 0.1158 | 9586.7ms | 7351818 | 30 | 3.28263e+08 | 2.85655e+06 | 0.264112 | 2.05371 | 7.83402 | 1.70633 | 0.0077805 | 0.0273714 | 0.00359436 | 3(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 2167.68 | 0.148328 | 5218.01ms | 7351818 | 30 | 6.90509e+08 | 3.23445e+06 | 0.0378963 | 2.29763 | 9.62643 | 1.64618 | 0.00782683 | 0.0537422 | 0.000571423 | 4(Tie) | true |
| Glaze STATISTICAL TIE | 2163.31 | 0.16113 | 5233.33ms | 7351818 | 40 | 1.09085e+09 | 3.24098e+06 | 0.149732 | 2.32165 | 10.4899 | 2.06504 | 0.00866054 | 0.0271855 | 0.00116121 | 4(Tie) | true |
