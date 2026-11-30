
----
### Marine IK Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 845.651 | 0.0975955 | 523.049ms | 4604 | 80 | 2054.18 | 5192.11 | 0.281747 | 2.91158 | 1(Win) | true |
| Jsonifier (two-stage) | 749.841 | 0.155905 | 589.984ms | 4604 | 30 | 2500.19 | 5855.53 | 0.103713 | 3.28611 | 2(Loss) | true |
| Glaze | 640.531 | 0.122825 | 697.285ms | 4604 | 4890 | 346635 | 6854.81 | 0.0656813 | 3.84942 | 3(Loss) | true |
| simdjson (reflection) | 626.277 | 0.196111 | 701.595ms | 4604 | 40 | 7561.43 | 7010.82 | 0.167673 | 3.93713 | 4(Loss) | true |
| simdjson (ondemand) | 500.734 | 0.267876 | 874.025ms | 4604 | 1280 | 706214 | 8768.57 | 0.102298 | 4.92854 | 5(Loss) | true |
