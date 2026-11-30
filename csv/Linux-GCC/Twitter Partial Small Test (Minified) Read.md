
----
### Twitter Partial Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 5943.46 | 0.108177 | 762.295ms | 2889 | 160 | 40.2351 | 463.562 | 0.576408 | 0.939276 | 3.76566 | 0.525095 | 0.000346141 | 1.08169e-05 | 0 | 1(Win) | true |
| Jsonifier | 5871.28 | 0.160597 | 761.874ms | 2889 | 2560 | 1453.93 | 469.262 | 0.305263 | 0.952075 | 3.76566 | 0.525095 | 0.000348304 | 6.07098e-05 | 3.96169e-05 | 2(Loss) | true |
| simdjson (ondemand) | 5577.54 | 0.283293 | 763.675ms | 2889 | 40 | 78.3327 | 493.975 | 0.00168702 | 0.995682 | 3.89789 | 0.417792 | 0.000908619 | 0.000103842 | 0.000103842 | 3(Loss) | true |
| simdjson (reflection) | 5512.64 | 0.119645 | 759.523ms | 2889 | 320 | 114.423 | 499.791 | 0.0331279 | 1.02473 | 3.87643 | 0.42333 | 0.000358039 | 2.81239e-05 | 9.7352e-06 | 4(Loss) | true |
| Glaze | 3162.45 | 0.0831454 | 802.525ms | 2889 | 160 | 83.9546 | 871.212 | 0.0114769 | 1.70138 | 7.24922 | 1.24264 | 0.000354794 | 8.65351e-06 | 0 | 5(Loss) | true |
