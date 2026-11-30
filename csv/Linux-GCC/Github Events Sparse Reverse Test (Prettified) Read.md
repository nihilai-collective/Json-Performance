
----
### Github Events Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 6549.64 | 0.0160063 | 1681.02ms | 65103 | 640 | 1473.42 | 9479.47 | 0.0590566 | 0.78999 | 3.76749 | 0.585211 | 0.00135432 | 2.56805e-06 | 1.20002e-07 | 1(Win) | true |
| simdjson (ondemand) | 4860.01 | 0.0553858 | 2011.08ms | 65103 | 320 | 16020.4 | 12775.1 | 0.0797352 | 1.05998 | 5.05324 | 0.792683 | 0.00177762 | 2.30404e-06 | 4.80009e-08 | 2(Loss) | true |
