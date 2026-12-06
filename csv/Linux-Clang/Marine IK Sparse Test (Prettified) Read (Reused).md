
----
### Marine IK Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| simdjson (ondemand) | 9706.67 | 0.120413 | 9261.02ms | 7351818 | 320 | 2.42075e+08 | 722312 | 0.163771 | 0.524371 | 2.49445 | 0.256627 | 0.000958124 | 0.0424001 | 7.86655e-05 | 1(Win) | true |
| Jsonifier (generic) | 9513.64 | 0.0795211 | 9535.28ms | 7351818 | 640 | 2.19807e+08 | 736967 | 0.218258 | 0.54006 | 2.25897 | 0.261918 | 0.00243975 | 0.0423652 | 9.02103e-05 | 2(Loss) | true |
