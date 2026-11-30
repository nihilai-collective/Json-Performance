
----
### Twitter Small Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 5127.48 | 0.0863745 | 782.068ms | 3770 | 4890 | 1793.72 | 701.192 | 0.0561434 | 1.06222 | 4.38707 | 0.663675 | 0.00100183 | 4.47511e-05 | 2.08838e-05 | 1(Win) | true |
| simdjson (ondemand) | 4577.68 | 0.0748228 | 791.422ms | 3770 | 2560 | 884.096 | 785.409 | 0.0790166 | 1.17832 | 5.05544 | 0.702388 | 0.000535788 | 1.13975e-05 | 1.55421e-06 | 2(Loss) | true |
