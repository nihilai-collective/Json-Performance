
----
### Apache Builds Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 15224.9 | 0.227072 | 25.5265ms | 3643 | 320 | 85.9185 | 228.194 | 0.0136964 | 0.143551 | 1(Win) | true |
| Glaze | 4404.32 | 0.0583489 | 84.91ms | 3682 | 160 | 34.6254 | 797.269 | 0.0399962 | 0.543074 | 2(Loss) | true |
| simdjson (reflection) | 562.099 | 0.0657069 | 633.207ms | 3643 | 80 | 1319.49 | 6180.82 | 0.0363897 | 4.38484 | 3(Loss) | true |
