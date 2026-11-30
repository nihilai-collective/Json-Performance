
----
### Marine IK Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 7779.38 | 0.0666048 | 5751.28ms | 7351818 | 320 | 1.15308e+08 | 901260 | 0.486396 | 0.650689 | 2.9452 | 0.432013 | 0.00198361 | 0.0635103 | 1.60764e-05 | 1(Win) | true |
| simdjson (ondemand) | 6162.58 | 0.0548058 | 7225.82ms | 7351818 | 80 | 3.11034e+07 | 1.13771e+06 | 0.0788056 | 0.81903 | 4.22109 | 0.606502 | 0.00108239 | 0.0847908 | 3.81487e-05 | 2(Loss) | true |
