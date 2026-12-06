
----
### Canada Small Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 10148.1 | 0.0333906 | 817.403ms | 11579 | 320 | 42.2448 | 1088.15 | 0.0450678 | 0.526795 | 2.69773 | 0.360307 | 0.000326291 | 4.58805e-06 | 2.69885e-07 | 1(Win) | true |
| simdjson (ondemand) | 8623.37 | 0.0461547 | 838.419ms | 11579 | 4890 | 1708.16 | 1280.54 | 0.0149171 | 0.616576 | 2.96304 | 0.362294 | 0.000306439 | 1.05614e-05 | 1.34225e-06 | 2(Loss) | true |
