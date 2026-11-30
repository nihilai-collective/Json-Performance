
----
### Random Small Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3102.54 | 0.0481976 | 980.851ms | 8150 | 4890 | 7129.21 | 2505.19 | 0.147828 | 1.68149 | 7.45252 | 1.3081 | 0.0026766 | 1.37002e-05 | 1.75643e-06 | 1(Win) | true |
| simdjson (ondemand) | 2625.52 | 0.0986117 | 1026.08ms | 8150 | 1280 | 10908.1 | 2960.34 | 0.0863544 | 1.97996 | 8.8546 | 1.39117 | 0.00295629 | 1.5625e-05 | 3.35506e-06 | 2(Loss) | true |
