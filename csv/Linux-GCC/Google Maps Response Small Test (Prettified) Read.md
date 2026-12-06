
----
### Google Maps Response Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2635.44 | 0.118218 | 1060.06ms | 9378 | 40 | 643.789 | 3393.57 | 0.096903 | 1.97833 | 9.17829 | 1.56057 | 0.000522499 | 2.13265e-05 | 7.99744e-06 | 1(Win) | true |
| simdjson (ondemand) | 2241.19 | 0.0344812 | 1118.59ms | 9378 | 4890 | 9258.44 | 3990.54 | 0.0887995 | 2.3269 | 9.74462 | 1.71838 | 0.00046009 | 7.7434e-05 | 4.38742e-05 | 2(Loss) | true |
