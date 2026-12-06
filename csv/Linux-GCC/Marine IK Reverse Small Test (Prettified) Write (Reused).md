
----
### Marine IK Reverse Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 9339.95 | 0.0451607 | 261.283ms | 24893 | 160 | 210.818 | 2541.75 | 0.131973 | 0.262288 | 1(Win) | true |
| Glaze | 3951.46 | 0.0539577 | 598.144ms | 24579 | 80 | 819.615 | 5932.07 | 0.00252869 | 0.623695 | 2(Loss) | true |
| simdjson (reflection) | 541.826 | 0.138849 | 4385.05ms | 24893 | 640 | 2.36866e+06 | 43814.4 | 0.0845965 | 4.56659 | 3(Loss) | true |
