
----
### Marine IK Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 10219.1 | 0.0938033 | 8837.87ms | 7351818 | 160 | 6.62701e+07 | 686090 | 0.118128 | 0.495342 | 2.24534 | 0.257056 | 0.00194719 | 0.0423696 | 9.74844e-06 | 1(Win) | true |
| simdjson (ondemand) | 9384.91 | 0.0973187 | 9625.3ms | 7351818 | 30 | 1.58578e+07 | 747076 | 0.0602164 | 0.538194 | 2.64671 | 0.256646 | 0.00109046 | 0.042413 | 0.000200218 | 2(Loss) | true |
