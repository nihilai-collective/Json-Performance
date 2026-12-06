
----
### Marine IK Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 7776.51 | 0.107699 | 5741.07ms | 7351818 | 80 | 7.54285e+07 | 901592 | 0.190608 | 0.655908 | 2.94544 | 0.432037 | 0.002509 | 0.0635701 | 1.35545e-05 | 1(Win) | true |
| simdjson (ondemand) | 6040.89 | 0.118463 | 7403.05ms | 7351818 | 80 | 1.51233e+08 | 1.16063e+06 | 0.00823515 | 0.843666 | 4.22082 | 0.606498 | 0.00115741 | 0.0847879 | 0.000271887 | 2(Loss) | true |
