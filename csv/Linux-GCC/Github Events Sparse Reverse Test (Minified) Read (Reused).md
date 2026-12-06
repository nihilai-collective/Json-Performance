
----
### Github Events Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 6425.24 | 0.0617468 | 1532.62ms | 53331 | 320 | 7644.7 | 7915.72 | 0.0152758 | 0.80546 | 4.03445 | 0.656185 | 0.00165019 | 4.98069e-06 | 3.51578e-07 | 1(Win) | true |
| simdjson (ondemand) | 4268.03 | 0.0197633 | 1931.81ms | 53331 | 4890 | 27122.6 | 11916.6 | 0.0401411 | 1.20476 | 5.71129 | 0.924041 | 0.00244966 | 3.36671e-06 | 3.9879e-07 | 2(Loss) | true |
