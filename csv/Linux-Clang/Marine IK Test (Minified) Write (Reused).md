
----
### Marine IK Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1659.72 | 0.0539482 | 7177.44ms | 1922245 | 40 | 1.42023e+07 | 1.10452e+06 | 1.46189 | 1.49169 | 1(Win) | true |
| Glaze | 650.55 | 0.0334745 | 8319.19ms | 1833577 | 80 | 6.47673e+07 | 2.68794e+06 | 0.489645 | 3.80577 | 2(Loss) | true |
