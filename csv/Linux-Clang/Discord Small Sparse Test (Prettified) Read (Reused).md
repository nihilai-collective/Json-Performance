
----
### Discord Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 5738.26 | 0.0437448 | 829.32ms | 6701 | 4890 | 1160.59 | 1113.68 | 0.00618482 | 0.928902 | 4.01582 | 0.564543 | 0.000599917 | 1.86463e-05 | 1.46485e-06 | 1(Win) | true |
| simdjson (ondemand) | 5292.59 | 0.0407039 | 838.411ms | 6701 | 4890 | 1181.2 | 1207.46 | 0.182787 | 1.00476 | 4.32712 | 0.525743 | 0.000497896 | 2.61231e-05 | 1.06812e-05 | 2(Loss) | true |
