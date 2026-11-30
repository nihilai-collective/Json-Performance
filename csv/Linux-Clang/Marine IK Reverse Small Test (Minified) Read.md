
----
### Marine IK Reverse Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 802.695 | 0.128117 | 1298.14ms | 4604 | 30 | 1473.34 | 5469.97 | 0.156247 | 6.34747 | 26.1134 | 5.61642 | 0.00456125 | 6.51607e-05 | 2.89603e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 671.018 | 0.162054 | 1397.47ms | 4604 | 2560 | 287846 | 6543.36 | 0.00195813 | 7.56473 | 31.2181 | 6.23719 | 0.00594329 | 0.000138806 | 5.82883e-05 | 2(Loss) | true |
| Glaze | 639.686 | 0.1233 | 1437.63ms | 4604 | 1280 | 91680.2 | 6863.86 | 0.111715 | 7.94536 | 34.5143 | 7.03932 | 0.00632127 | 0.000117086 | 3.91983e-05 | 3(Loss) | true |
| simdjson (ondemand) | 503.789 | 0.139133 | 1617.64ms | 4604 | 1280 | 188209 | 8715.38 | 0.20108 | 10.0809 | 40.8862 | 7.29301 | 0.00569783 | 0.000116916 | 4.46283e-05 | 4(Loss) | true |
