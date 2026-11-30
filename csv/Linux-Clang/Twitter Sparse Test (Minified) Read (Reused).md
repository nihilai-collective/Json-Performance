
----
### Twitter Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 7368.43 | 0.0452999 | 4212.32ms | 264040 | 1280 | 306757 | 34173.9 | 0.0318741 | 0.68554 | 3.34845 | 0.465252 | 0.0012762 | 2.08598e-06 | 7.57461e-07 | 1(Win) | true |
| simdjson (ondemand) | 6320.43 | 0.0231397 | 4783.99ms | 264040 | 4890 | 415595 | 39840.4 | 0.0354164 | 0.799213 | 3.80335 | 0.416931 | 0.000972056 | 2.5512e-06 | 1.35073e-06 | 2(Loss) | true |
