
----
### Github Events Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 9231.32 | 0.0857036 | 1417.4ms | 65103 | 30 | 996.769 | 6725.7 | 0.264362 | 0.5614 | 2.55808 | 0.325392 | 0.000569354 | 4.09607e-06 | 0 | 1(Win) | true |
| simdjson (ondemand) | 8109.35 | 0.0288663 | 1506.45ms | 65103 | 4890 | 23884.8 | 7656.23 | 0.121136 | 0.636155 | 2.85306 | 0.323011 | 0.00081646 | 7.18383e-06 | 4.19345e-06 | 2(Loss) | true |
