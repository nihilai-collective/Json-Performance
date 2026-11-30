
----
### Marine IK Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 1955.21 | 0.284583 | 967.245ms | 18245 | 160 | 102622 | 8899.2 | 0 | 1(Win) | true |
| simdjson (reflection) STATISTICAL TIE | 1816.45 | 0.20666 | 1044.38ms | 18245 | 1280 | 501608 | 9579 | 0.152185 | 2(Tie) | true |
| Jsonifier STATISTICAL TIE | 1806.51 | 0.229208 | 974.053ms | 18245 | 2560 | 1.24769e+06 | 9631.7 | 1.03323 | 2(Tie) | true |
| simdjson (ondemand) | 1237.57 | 0.209115 | 1409.06ms | 18245 | 4890 | 4.22692e+06 | 14059.6 | 0.0925002 | 4(Loss) | true |
| Glaze DID NOT CONVERGE | 1177.97 | 0.415935 | 1506.18ms | 18245 | 1280 | 4.83148e+06 | 14771 | 5.7095 | -(Loss) | false |
