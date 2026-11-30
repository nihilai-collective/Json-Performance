
----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 13681 | 0.0196585 | 2004.76ms | 183677 | 4890 | 30980.3 | 12803.8 | 0.0807517 | 0.374806 | 1.98065 | 0.113117 | 2.04135e-05 | 2.22784e-06 | 1.13674e-06 | 1(Win) | true |
| simdjson (stage-1) | 12852.5 | 0.0257557 | 2085.16ms | 183677 | 2560 | 31544.3 | 13629.1 | 0.368271 | 0.398152 | 2.13402 | 0.0823457 | 2.90209e-05 | 9.05972e-07 | 1.44615e-07 | 2(Loss) | true |
