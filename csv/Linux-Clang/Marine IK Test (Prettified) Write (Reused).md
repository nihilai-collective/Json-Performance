
----
### Marine IK Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 6395.65 | 0.136903 | 9504.69ms | 10018896 | 160 | 6.69297e+08 | 1.49395e+06 | 0.00241313 | 0.779898 | 3.30007 | 0.515412 | 0.000907583 | 0.0248568 | 0.000773836 | 1(Win) | true |
| Glaze | 4046.03 | 0.13501 | 7283.42ms | 9930228 | 160 | 1.59777e+09 | 2.34061e+06 | 0.00608852 | 1.24056 | 4.21632 | 0.484654 | 0.00103228 | 0.0219864 | 0.00086608 | 2(Loss) | true |
