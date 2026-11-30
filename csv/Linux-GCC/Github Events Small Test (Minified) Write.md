
----
### Github Events Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 11622.9 | 0.479232 | 18.9714ms | 1996 | 40 | 24.6404 | 163.775 | 0.0865757 | 0.176779 | 1(Win) | true |
| simdjson (reflection) | 10335.8 | 0.125064 | 21.1542ms | 1996 | 640 | 33.9527 | 184.169 | 0.516543 | 0.203624 | 2(Loss) | true |
| Glaze | 5475.81 | 0.0770325 | 37.8946ms | 1996 | 1280 | 91.7871 | 347.626 | 0.0285337 | 0.415161 | 3(Loss) | true |
