
----
### Apache Builds Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3830.88 | 0.0794939 | 4327.25ms | 124597 | 160 | 97275.9 | 31017.6 | 0.0308801 | 1.32026 | 6.0706 | 1.00998 | 0.00298467 | 2.05663e-06 | 1.00323e-07 | 1(Win) | true |
| simdjson (ondemand) | 3006.77 | 0.0216907 | 5213.95ms | 124597 | 4890 | 359309 | 39519.1 | 0.00565797 | 1.67627 | 6.89714 | 1.09779 | 0.00539724 | 7.79445e-06 | 4.29196e-06 | 2(Loss) | true |
