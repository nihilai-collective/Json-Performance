
----
### Discord Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 4782.49 | 0.0439972 | 818.596ms | 4857 | 1280 | 232.427 | 968.532 | 0.158755 | 1.11901 | 4.89911 | 0.738522 | 0.000586299 | 1.88195e-05 | 3.05616e-06 | 1(Win) | true |
| simdjson (ondemand) | 4167.47 | 0.0870535 | 833.528ms | 4857 | 4890 | 4577.98 | 1111.47 | 0.0389405 | 1.27281 | 5.4439 | 0.700845 | 0.000580782 | 3.97883e-05 | 2.02099e-05 | 2(Loss) | true |
