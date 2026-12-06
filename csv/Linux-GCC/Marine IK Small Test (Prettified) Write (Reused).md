
----
### Marine IK Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 9639.16 | 0.024739 | 251.534ms | 24893 | 320 | 118.792 | 2462.85 | 0.187186 | 0.254143 | 1(Win) | true |
| Glaze | 4109.98 | 0.17106 | 576.376ms | 24579 | 2560 | 243660 | 5703.28 | 0.229857 | 0.599669 | 2(Loss) | true |
| simdjson (reflection) | 565.033 | 0.0466802 | 4250.84ms | 24893 | 4890 | 1.88097e+06 | 42014.9 | 0.00177487 | 4.37904 | 3(Loss) | true |
