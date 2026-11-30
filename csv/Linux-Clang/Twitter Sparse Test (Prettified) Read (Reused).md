
----
### Twitter Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 8267.21 | 0.037168 | 4967.79ms | 360584 | 4890 | 1.16881e+06 | 41595.6 | 0.0102679 | 0.611124 | 2.88049 | 0.364035 | 0.000857776 | 5.16601e-06 | 3.38181e-06 | 1(Win) | true |
| simdjson (ondemand) | 7666.14 | 0.129121 | 5318.67ms | 360584 | 30 | 100640 | 44856.9 | 0.0767037 | 0.659815 | 3.13612 | 0.322212 | 0.000743978 | 7.5803e-06 | 7.11808e-06 | 2(Loss) | true |
