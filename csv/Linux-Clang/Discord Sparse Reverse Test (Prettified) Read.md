
----
### Discord Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2505.66 | 0.0166624 | 3936.75ms | 83958 | 4890 | 138632 | 31955.1 | 0.0327422 | 2.03775 | 9.42106 | 1.74157 | 0.00301262 | 8.03304e-06 | 3.72667e-06 | 1(Win) | true |
| simdjson (ondemand) | 1964.8 | 0.0292121 | 4816.14ms | 83958 | 2560 | 362787 | 40751.4 | 0.0476884 | 2.61203 | 11.9885 | 1.93473 | 0.00431192 | 3.15634e-05 | 2.27839e-05 | 2(Loss) | true |
