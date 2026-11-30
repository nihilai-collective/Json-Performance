
----
### Canada Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1449.67 | 0.0758777 | 8698.2ms | 2090326 | 320 | 3.48393e+08 | 1.37514e+06 | 0.11186 | 3.4537 | 10.7253 | 0.775467 | 0.00474155 | 0.0517803 | 0.000238019 | 1(Win) | true |
| Glaze | 990.569 | 0.0886338 | 6262.57ms | 2090234 | 80 | 2.54512e+08 | 2.01238e+06 | 0.0803463 | 5.07729 | 9.33809 | 0.533136 | 0.000235237 | 0.0432704 | 0.000537494 | 2(Loss) | true |
