
----
### Twitter Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 6351.07 | 0.0556067 | 755.355ms | 2889 | 4890 | 284.554 | 433.811 | 0.129862 | 0.881991 | 3.45725 | 0.469713 | 0.000558921 | 3.7941e-05 | 4.31791e-06 | 1(Win) | true |
| simdjson (ondemand) | 5590.84 | 0.12311 | 760.811ms | 2889 | 160 | 58.8906 | 492.8 | 0.0913984 | 0.997514 | 3.77674 | 0.417099 | 0.000886985 | 8.65351e-05 | 1.08169e-05 | 2(Loss) | true |
