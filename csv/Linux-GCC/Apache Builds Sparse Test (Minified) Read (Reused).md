
----
### Apache Builds Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3764.44 | 0.0728169 | 3642.58ms | 94653 | 1280 | 390251 | 23979.2 | 0.0587606 | 1.3453 | 6.99219 | 1.20741 | 0.00238554 | 1.46093e-05 | 9.83857e-06 | 1(Win) | true |
| simdjson (ondemand) | 2251.32 | 0.0273087 | 5253.58ms | 94653 | 4890 | 586278 | 40095.6 | 0.0208221 | 2.25091 | 8.81229 | 1.54222 | 0.0071376 | 1.47433e-05 | 9.48249e-06 | 2(Loss) | true |
