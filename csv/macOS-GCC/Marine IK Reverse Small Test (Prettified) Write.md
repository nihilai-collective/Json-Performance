
----
### Marine IK Reverse Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 8679.8 | 0.253304 | 276.966ms | 24893 | 4890 | 234707 | 2735.06 | 0.137818 | 1(Win) | true |
| Glaze | 3333.64 | 0.544603 | 720.874ms | 24579 | 30 | 43992 | 7031.47 | 0 | 2(Loss) | true |
| simdjson (reflection) | 325.738 | 0.13458 | 7447.61ms | 24893 | 160 | 1.53922e+06 | 72880 | 0.214686 | 3(Loss) | true |
