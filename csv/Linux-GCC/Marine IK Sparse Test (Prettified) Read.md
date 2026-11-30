
----
### Marine IK Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 10195.7 | 0.0862164 | 8863.09ms | 7351818 | 320 | 1.12482e+08 | 687666 | 0.142289 | 0.49616 | 2.24539 | 0.257068 | 0.00195843 | 0.0423766 | 2.03309e-05 | 1(Win) | true |
| simdjson (ondemand) | 9517.41 | 0.0889747 | 9543.07ms | 7351818 | 40 | 1.71848e+07 | 736675 | 0.164883 | 0.529856 | 2.64676 | 0.256658 | 0.00109589 | 0.0424226 | 1.84206e-05 | 2(Loss) | true |
