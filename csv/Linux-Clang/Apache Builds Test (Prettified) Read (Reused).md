
----
### Apache Builds Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2583.13 | 0.0165694 | 6603.22ms | 124597 | 4890 | 284084 | 46000.3 | 0.00642677 | 1.955 | 8.91131 | 1.56776 | 0.00439377 | 1.07931e-05 | 7.08706e-06 | 1(Win) | true |
| simdjson (ondemand) | 2163.67 | 0.0821025 | 7482.41ms | 124597 | 160 | 325285 | 54918.1 | 0.0156572 | 2.34251 | 9.98301 | 1.70909 | 0.00636597 | 4.46439e-06 | 1.90615e-06 | 2(Loss) | true |
