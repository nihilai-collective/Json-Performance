
----
### Twitter Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 6312.42 | 0.0564951 | 7915.04ms | 466906 | 320 | 508204 | 70539.7 | 0.0215612 | 0.810723 | 4.33232 | 0.70544 | 0.0011499 | 1.09096e-06 | 4.21659e-07 | 1(Win) | true |
| simdjson (ondemand) | 4498.64 | 0.035994 | 5455.38ms | 466906 | 1280 | 1.62467e+06 | 98980.1 | 0.00452684 | 1.12405 | 5.73521 | 0.842746 | 0.00197873 | 1.90416e-06 | 9.53752e-07 | 2(Loss) | true |
