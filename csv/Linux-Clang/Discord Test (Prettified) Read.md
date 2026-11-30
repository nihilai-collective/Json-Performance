
----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2950.74 | 0.115635 | 3464.74ms | 83958 | 1280 | 1.26025e+06 | 27135.1 | 0.0298072 | 1.70202 | 7.55435 | 1.53342 | 0.00342775 | 2.06856e-05 | 1.07755e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 2437.13 | 0.0699924 | 4057.99ms | 83958 | 2560 | 1.35365e+06 | 32853.6 | 0.041179 | 2.05803 | 9.30405 | 1.59149 | 0.00409934 | 3.62532e-05 | 2.02389e-05 | 2(Loss) | true |
| Glaze | 2149.03 | 0.0685285 | 4500.58ms | 83958 | 2560 | 1.66886e+06 | 37257.9 | 0.145575 | 2.34649 | 10.6048 | 2.17333 | 0.0068979 | 3.84028e-05 | 1.6126e-05 | 3(Loss) | true |
| simdjson (ondemand) | 1341.32 | 0.0960951 | 6713.61ms | 83958 | 1280 | 4.21186e+06 | 59694 | 0.0930837 | 3.70227 | 15.4652 | 2.44278 | 0.00802175 | 8.25748e-05 | 4.42371e-05 | 4(Loss) | true |
