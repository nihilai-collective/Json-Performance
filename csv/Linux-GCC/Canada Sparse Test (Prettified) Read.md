
----
### Canada Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 11438.4 | 0.131018 | 5640.43ms | 5212421 | 40 | 1.29678e+07 | 434584 | 0.0318537 | 0.441872 | 1.95455 | 0.198819 | 0.00212891 | 0.039397 | 3.39094e-06 | 1(Win) | true |
| simdjson (ondemand) | 9815.08 | 0.0539484 | 6558.71ms | 5212421 | 640 | 4.7778e+07 | 506461 | 0.101098 | 0.514771 | 2.27766 | 0.202786 | 0.00214122 | 0.039429 | 3.30551e-06 | 2(Loss) | true |
