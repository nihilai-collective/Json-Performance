
----
### Apache Builds Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2099.49 | 0.0398626 | 6293.92ms | 94653 | 640 | 187998 | 42995.3 | 0.00242026 | 2.4061 | 11.2247 | 2.04994 | 0.00600521 | 2.4778e-05 | 1.98092e-05 | 1(Win) | true |
| simdjson (ondemand) | 1684.99 | 0.0602468 | 7338.74ms | 94653 | 320 | 333345 | 53572 | 0.00541357 | 2.99742 | 12.7471 | 2.23058 | 0.00858342 | 2.77659e-05 | 2.26155e-05 | 2(Loss) | true |
