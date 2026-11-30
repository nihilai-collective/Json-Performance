
----
### Github Events Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 15351.4 | 0.134813 | 1111.53ms | 58581 | 30 | 722.116 | 3639.23 | 0.0329849 | 0.327443 | 1.11758 | 0.15476 | 8.47829e-05 | 7.51097e-05 | 2.95887e-05 | 1(Win) | true |
| Glaze | 5610.05 | 0.15555 | 1741.88ms | 58581 | 4890 | 1.17336e+06 | 9958.41 | 0.166984 | 0.896263 | 2.55385 | 0.36587 | 3.78411e-05 | 2.51203e-05 | 1.19597e-05 | 2(Loss) | true |
