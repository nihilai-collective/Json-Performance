
----
### Random Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2814.53 | 0.0777744 | 891.207ms | 4926 | 160 | 269.632 | 1669.12 | 0.0322129 | 1.87525 | 8.15185 | 1.43402 | 0.00221529 | 4.69448e-05 | 6.34389e-06 | 1(Win) | true |
| simdjson (ondemand) | 2329.17 | 0.103409 | 928.346ms | 4926 | 80 | 348.009 | 2016.94 | 0.019216 | 2.2567 | 9.65408 | 1.46975 | 0.00220767 | 5.07511e-06 | 0 | 2(Loss) | true |
