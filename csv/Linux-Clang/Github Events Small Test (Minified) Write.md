
----
### Github Events Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 9515.33 | 0.531893 | 752.038ms | 1996 | 2560 | 2898.43 | 200.049 | 0.191726 | 0.641166 | 1.63403 | 0.252557 | 0.000519594 | 4.85346e-05 | 7.43675e-06 | 1(Win) | true |
| Glaze | 3908.49 | 0.38206 | 781.791ms | 1996 | 1280 | 4431.77 | 487.026 | 0.317176 | 1.39638 | 3.74549 | 0.58517 | 0.000512353 | 6.26253e-05 | 1.76134e-05 | 2(Loss) | true |
