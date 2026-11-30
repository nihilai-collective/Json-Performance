
----
### Marine IK Reverse Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2278.81 | 0.175214 | 929.042ms | 4918 | 640 | 8322.97 | 2058.17 | 0.0512177 | 2.30502 | 7.049 | 1.10126 | 0.000337408 | 5.62347e-05 | 1.27084e-05 | 1(Win) | true |
| simdjson (reflection) | 1770.21 | 0.330369 | 983.447ms | 4918 | 80 | 6129.37 | 2649.5 | 0.0509271 | 2.95445 | 9.70862 | 0.821675 | 0.000790464 | 5.08337e-05 | 0 | 2(Loss) | true |
| Glaze | 1229.64 | 0.209324 | 1086.51ms | 4604 | 320 | 17877.4 | 3570.73 | 0.00647668 | 4.2349 | 12.7735 | 1.08666 | 0.000460876 | 8.82385e-05 | 4.07255e-05 | 3(Loss) | true |
