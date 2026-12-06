
----
### Discord Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3669.14 | 0.0998159 | 2591.07ms | 83958 | 1280 | 607304 | 21822.2 | 0.123403 | 0.673966 | 1(Win) | true |
| Jsonifier (two-stage) | 3248.33 | 0.087068 | 2786.47ms | 83958 | 2560 | 1.17913e+06 | 24649.2 | 0.174457 | 0.761337 | 2(Loss) | true |
| simdjson (reflection) | 2798.18 | 0.0486017 | 3196.87ms | 83958 | 4890 | 945768 | 28614.5 | 0.184969 | 0.883996 | 3(Loss) | true |
| simdjson (ondemand) | 2562.92 | 0.0844098 | 3492.61ms | 83958 | 1280 | 890124 | 31241.2 | 0.0157369 | 0.965214 | 4(Loss) | true |
| Glaze | 2390.49 | 0.0530911 | 3690.33ms | 83958 | 4890 | 1.54634e+06 | 33494.7 | 0.136846 | 1.03489 | 5(Loss) | true |
