
----
### Twitter Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 6105.13 | 0.0281952 | 8082.36ms | 466906 | 4890 | 2.0679e+06 | 72934.8 | 0.229878 | 0.827333 | 4.42067 | 0.717746 | 0.00113606 | 4.37243e-06 | 2.9297e-06 | 1(Win) | true |
| simdjson (ondemand) | 4507.96 | 0.0549772 | 5441.25ms | 466906 | 1280 | 3.77463e+06 | 98775.6 | 0.0132317 | 1.12029 | 5.69042 | 0.833326 | 0.00182666 | 1.15203e-05 | 4.90597e-06 | 2(Loss) | true |
