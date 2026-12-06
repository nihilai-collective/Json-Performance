
----
### Random Small Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1626.74 | 0.0861944 | 1020.01ms | 5094 | 640 | 4240.55 | 2986.36 | 0.0248987 | 3.20803 | 13.2782 | 2.4205 | 0.00453812 | 8.64988e-05 | 4.20225e-05 | 1(Win) | true |
| simdjson (ondemand) | 1478.36 | 0.0914491 | 1047.72ms | 5094 | 160 | 1444.9 | 3286.09 | 0.143614 | 3.5285 | 15.0821 | 2.44817 | 0.00418752 | 6.50275e-05 | 4.04888e-05 | 2(Loss) | true |
