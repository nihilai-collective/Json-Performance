
----
### Twitter Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 5276.79 | 0.0314736 | 5583.69ms | 264040 | 2560 | 577474 | 47719.9 | 0.026167 | 0.955182 | 5.07354 | 0.846145 | 0.00175453 | 4.29918e-06 | 2.65407e-06 | 1(Win) | true |
| simdjson (ondemand) | 4029.03 | 0.0295661 | 7065.53ms | 264040 | 2560 | 874110 | 62498.5 | 0.0359049 | 1.25477 | 6.25693 | 0.933029 | 0.00245471 | 6.74466e-06 | 4.61578e-06 | 2(Loss) | true |
