
----
### Marine IK Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1453.01 | 0.256014 | 7255.66ms | 7351818 | 30 | 4.57827e+09 | 4.82532e+06 | 0.94208 | 3.4867 | 14.8398 | 3.07181 | 0.0110844 | 0.183866 | 0.00385256 | 1(Win) | true |
| simdjson (ondemand) | 934.421 | 0.268784 | 5260.82ms | 7351818 | 40 | 1.62694e+10 | 7.5033e+06 | 0.0410209 | 5.46459 | 25.994 | 5.09828 | 0.0105222 | 0.435865 | 0.00827281 | 2(Loss) | true |
