
----
### Marine IK Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 11068.2 | 0.0347837 | 220.541ms | 24893 | 160 | 89.0581 | 2144.87 | 0.0177781 | 0.220822 | 1(Win) | true |
| Glaze | 3503.74 | 0.102616 | 683.267ms | 24579 | 30 | 1413.89 | 6690.1 | 0.00348762 | 0.703654 | 2(Loss) | true |
| simdjson (reflection) | 534.223 | 0.0468551 | 4549.38ms | 24893 | 4890 | 2.11998e+06 | 44438 | 0.0411178 | 4.63139 | 3(Loss) | true |
