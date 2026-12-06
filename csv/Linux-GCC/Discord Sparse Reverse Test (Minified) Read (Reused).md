
----
### Discord Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2319.57 | 0.037759 | 3336.17ms | 56369 | 640 | 49010.3 | 23175.7 | 0.0265637 | 2.18532 | 11.4616 | 2.12846 | 0.00301848 | 5.68242e-06 | 2.16209e-06 | 1(Win) | true |
| simdjson (ondemand) | 1516.99 | 0.017863 | 4554.43ms | 56369 | 4890 | 195944 | 35437 | 0.0206117 | 3.36902 | 15.0958 | 2.65643 | 0.0100222 | 1.66991e-05 | 8.39125e-06 | 2(Loss) | true |
