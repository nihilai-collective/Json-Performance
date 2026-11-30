
----
### Discord Small Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3159.39 | 0.0690741 | 862.344ms | 4857 | 4890 | 5014.99 | 1466.11 | 0.0162995 | 1.67316 | 7.25551 | 1.28804 | 0.000463144 | 3.57042e-05 | 1.86942e-05 | 1(Win) | true |
| simdjson (ondemand) | 2203.1 | 0.0945449 | 929.09ms | 4857 | 640 | 2528.85 | 2102.49 | 0.380977 | 2.38168 | 10.6638 | 1.64937 | 0.00180699 | 1.44765e-05 | 1.9302e-06 | 2(Loss) | true |
