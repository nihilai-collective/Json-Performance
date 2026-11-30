
----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2338.33 | 0.277777 | 9245.64ms | 7351818 | 30 | 2.0811e+09 | 2.9984e+06 | 0.779839 | 1.05866 | 1(Win) | true |
| Jsonifier | 2226.63 | 0.300817 | 9806.19ms | 7351818 | 80 | 7.17773e+09 | 3.14881e+06 | 0.927766 | 1.11174 | 2(Loss) | true |
| Glaze | 1785.76 | 0.199672 | 5896.52ms | 7351818 | 30 | 1.84374e+09 | 3.92619e+06 | 1.61544 | 1.38625 | 3(Loss) | true |
| simdjson (ondemand) DID NOT CONVERGE | 1710.94 | 0.286446 | 5840.92ms | 7351818 | 30 | 4.13359e+09 | 4.09789e+06 | 2.71943 | 1.4469 | -(Loss) | false |
