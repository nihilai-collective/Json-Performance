
----
### Discord Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1019.62 | 0.0396785 | 8947.35ms | 83958 | 4890 | 4.74753e+06 | 78527.9 | 0.016766 | 4.96012 | 23.517 | 4.82481 | 0.00673065 | 2.4881e-05 | 1.2773e-05 | 1(Win) | true |
| simdjson (ondemand) | 321.214 | 0.0304807 | 6674.83ms | 83958 | 640 | 3.69459e+06 | 249269 | 0.00652639 | 15.7413 | 92.4134 | 18.4849 | 0.02056 | 4.48699e-05 | 3.37408e-05 | 2(Loss) | true |
