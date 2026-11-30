
----
### Twitter Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 6142.77 | 0.0313807 | 6337.54ms | 360584 | 2560 | 790041 | 55981.2 | 0.0799009 | 0.821285 | 4.25219 | 0.660726 | 0.00135109 | 5.03957e-06 | 3.25319e-06 | 1(Win) | true |
| simdjson (ondemand) | 4949.01 | 0.0409803 | 7704.92ms | 360584 | 160 | 129732 | 69484.6 | 0.000620638 | 1.02151 | 5.03783 | 0.715279 | 0.00203987 | 1.66397e-06 | 8.31984e-07 | 2(Loss) | true |
