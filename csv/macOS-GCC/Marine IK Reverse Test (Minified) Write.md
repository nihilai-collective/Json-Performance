
----
### Marine IK Reverse Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1820.67 | 0.125806 | 6708.18ms | 1922245 | 40 | 6.41822e+07 | 1.00688e+06 | 0.92385 | 1(Win) | true |
| simdjson (reflection) | 1287.18 | 1.00179 | 9698.85ms | 1922245 | 30 | 6.1068e+09 | 1.4242e+06 | 1.19078 | 2(Loss) | true |
| Glaze | 925.058 | 0.53356 | 6254.18ms | 1833577 | 160 | 1.6276e+10 | 1.8903e+06 | 1.55914 | 3(Loss) | true |
