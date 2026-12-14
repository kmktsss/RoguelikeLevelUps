window.RLU.UTILS = { 
    getActorValueColor:(actorValue) =>{
        const red = ["OneHanded","Block","TwoHanded","Smithing","Archery","HeavyArmor"];
        const blue = ["Destruction","Restoration","Enchanting","Alteration","Illusion","Conjuration"];
        const green = ["Alchemy","Lockpicking","Pickpocket","Speech","LightArmor","Sneak"];
        if(red.includes(actorValue)) return "red";
        else if (blue.includes(actorValue)) return "blue";
        else if (green.includes(actorValue)) return "green";
        return "gold";
    },
    toRoman:(num)=> {
        const map = ['I', 'II', 'III', 'IV', 'V', 'VI', 'VII'];
        return map[num - 1] || String(num);
    }
}