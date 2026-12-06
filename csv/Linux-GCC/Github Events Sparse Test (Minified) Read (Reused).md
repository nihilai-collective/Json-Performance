
----
### Github Events Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 9517.4 | 0.0410412 | 1272.86ms | 53331 | 4890 | 23521.9 | 5343.94 | 0.107693 | 0.544696 | 2.64338 | 0.346009 | 0.000597346 | 8.00649e-06 | 4.41737e-06 | 1(Win) | true |
| simdjson (ondemand) | 7017.82 | 0.0633612 | 1448.19ms | 53331 | 40 | 843.456 | 7247.32 | 0.0258649 | 0.724772 | 3.24999 | 0.388273 | 0.000963792 | 5.15648e-06 | 4.68771e-07 | 2(Loss) | true |
