
----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2079.15 | 0.192497 | 2953.82ms | 65103 | 640 | 2.11476e+06 | 29861.8 | 0.126334 | 1.18968 | 1(Win) | true |
| simdjson (reflection) | 2006.79 | 0.128688 | 3142.15ms | 65103 | 2560 | 4.05803e+06 | 30938.5 | 0.1237 | 1.23259 | 2(Loss) | true |
| Jsonifier (two-stage) | 1803.73 | 0.631108 | 3358.34ms | 65103 | 80 | 3.77536e+06 | 34421.6 | 0.542561 | 1.37141 | 3(Loss) | true |
| Glaze | 1630.41 | 0.0627494 | 3862.84ms | 65103 | 4890 | 2.79212e+06 | 38080.6 | 0.732647 | 1.51742 | 4(Loss) | true |
| simdjson (ondemand) | 1527.1 | 0.263808 | 4213.11ms | 65103 | 320 | 3.68123e+06 | 40656.9 | 0.157756 | 1.62017 | 5(Loss) | true |
